/* Linux USB capture with verified identity. Legacy UDP requires explicit metadata. */
#include "wrist_sdk.h"
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/random.h>
#include <sys/socket.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

typedef struct {
  int fd, usb, ready, have_status, have_hand, fallback, failed;
  uint8_t mac[6];
  uint32_t token;
  wrist_status status;
  wrist_hand hand;
  char masked[12];
  uint64_t emitted_emg, emitted_imu, last_emg, last_imu;
  const char *identity, *side;
  struct sockaddr_in sync_peer;
} platform;

static volatile sig_atomic_t running = 1;
static void stop(int sig) {
  (void)sig;
  running = 0;
}

static uint64_t clock_us(clockid_t id) {
  struct timespec t;
  if (clock_gettime(id, &t))
    return 0;
  return (uint64_t)t.tv_sec * 1000000ULL + (uint64_t)t.tv_nsec / 1000ULL;
}

static int64_t host_clock(void) { return (int64_t)clock_us(CLOCK_REALTIME); }

static int send_bytes(platform *s, const uint8_t *p, size_t n) {
  if (!s->usb)
    return sendto(s->fd, p, n, 0, (struct sockaddr *)&s->sync_peer,
                  sizeof(s->sync_peer)) == (ssize_t)n
               ? 0
               : -1;
  uint64_t until = clock_us(CLOCK_MONOTONIC) + 1000000ULL;
  size_t done = 0;
  while (done < n) {
    ssize_t k = write(s->fd, p + done, n - done);
    if (k > 0) {
      done += (size_t)k;
      continue;
    }
    if (k < 0 && errno != EINTR && errno != EAGAIN)
      return -1;
    if (clock_us(CLOCK_MONOTONIC) > until)
      return -1;
    struct pollfd fd = {s->fd, POLLOUT, 0};
    if (poll(&fd, 1, 20) < 0 && errno != EINTR)
      return -1;
  }
  return done == n ? 0 : -1;
}

static int drain_session(wrist_session *session, platform *p) {
  uint8_t tx[64];
  uint8_t tx_stream = 0;
  size_t tx_len;
  while ((tx_len = wrist_session_pop_tx(session, &tx_stream, tx, sizeof(tx))) >
         0) {
    (void)tx_stream;
    if (send_bytes(p, tx, tx_len) != 0)
      return -1;
  }

  wrist_emg_sample emg[64];
  size_t n;
  while ((n = wrist_session_drain_emg(session, emg, 64)) > 0) {
    if (p->usb && !p->ready)
      continue;
    for (size_t i = 0; i < n; i++) {
      const wrist_emg_sample *s = &emg[i];
      int valid = (s->flags & WRIST_FLAG_TIME_VALID) ? 1 : 0;
      printf("emg,%s,%s,%u,%u,%d,%lld", p->identity, p->side,
             (unsigned)s->seq, (unsigned)s->device_us, valid,
             (long long)s->host_us);
      for (unsigned ch = 0; ch < 16; ch++)
        printf(",%d", (int)s->counts[ch]);
      printf(",%02x%02x%02x%02x%02x%02x\n", s->status[0], s->status[1],
             s->status[2], s->status[3], s->status[4], s->status[5]);
      p->emitted_emg++;
      p->last_emg = clock_us(CLOCK_MONOTONIC);
    }
  }

  wrist_imu_sample imu[24];
  while ((n = wrist_session_drain_imu(session, imu, 24)) > 0) {
    if (p->usb && !p->ready)
      continue;
    for (size_t i = 0; i < n; i++) {
      const wrist_imu_sample *s = &imu[i];
      int valid = (s->flags & WRIST_FLAG_TIME_VALID) ? 1 : 0;
      printf("imu,%s,%s,%u,%u,%u,%d,%lld", p->identity, p->side,
             (unsigned)s->packet_seq, (unsigned)s->index,
             (unsigned)s->device_us, valid, (long long)s->host_us);
      for (unsigned ch = 0; ch < 9; ch++)
        printf(",%d", (int)s->axes[ch]);
      for (unsigned ch = 0; ch < 4; ch++)
        printf(",%d", (int)s->q15[ch]);
      printf(",%u,%u\n", (unsigned)s->mag_device_us, (unsigned)s->time_flags);
      p->emitted_imu++;
      p->last_imu = clock_us(CLOCK_MONOTONIC);
    }
  }
  return 0;
}

static void handle_control(platform *s, uint8_t stream, const uint8_t *p,
                           size_t n) {
  if (stream != 10 || n < 2 || p[0] != 1)
    return;
  if (p[1] == 1) {
    if (wrist_parse_status(p, n, s->mac, &s->status) != WRIST_OK)
      s->failed = 1;
    else
      s->have_status = 1;
  } else if (p[1] == 15 || (p[1] == 13 && s->fallback)) {
    uint8_t tok[4];
    for (unsigned i = 0; i < 4; i++)
      tok[i] = (uint8_t)(s->token >> (8U * i));
    if (n < 6 || memcmp(p + 2, tok, 4) != 0)
      return;
    wrist_hand hand;
    uint8_t ver = (p[1] == 13) ? 1U : 2U;
    if (wrist_parse_hand_reply(WRIST_LINK_USB, ver, s->token, p, n, s->mac,
                               &hand) != WRIST_OK ||
        (s->have_hand && s->hand.hand_id != hand.hand_id)) {
      s->failed = 1;
    } else {
      s->hand = hand;
      s->have_hand = 1;
    }
  }
}

static int mac_parse(const char *s, uint8_t mac[6]) {
  if (strlen(s) != 12)
    return 0;
  for (unsigned i = 0; i < 6; i++) {
    char pair[3] = {s[2U * i], s[2U * i + 1U], 0};
    char *end;
    unsigned long v = strtoul(pair, &end, 16);
    if (*end || v > 255)
      return 0;
    mac[i] = (uint8_t)v;
  }
  return 1;
}

static int send_gw_cmd(platform *p, uint8_t cmd, const uint8_t *mac) {
  uint8_t bytes[64];
  size_t n = wrist_build_gateway_req(bytes, sizeof(bytes), cmd, 0, mac);
  return n ? send_bytes(p, bytes, n) : -1;
}

static int probe(platform *p, wrist_nbu_framer *framer) {
  uint64_t until = clock_us(CLOCK_MONOTONIC) + 3000000ULL, next = 0;
  while (running && clock_us(CLOCK_MONOTONIC) < until) {
    uint64_t now = clock_us(CLOCK_MONOTONIC);
    if (now >= next) {
      if (send_gw_cmd(p, WRIST_GW_DISCOVER, NULL))
        return 1;
      next = now + 500000ULL;
    }
    struct pollfd fd = {p->fd, POLLIN, 0};
    int rc = poll(&fd, 1, 50);
    if ((rc < 0 && errno != EINTR) ||
        (fd.revents & (POLLERR | POLLHUP | POLLNVAL)))
      return 1;
    if (rc <= 0)
      continue;
    uint8_t buf[4096];
    ssize_t n = read(p->fd, buf, sizeof(buf));
    if (n <= 0)
      continue;
    if (wrist_nbu_framer_push(framer, buf, (size_t)n) != WRIST_OK)
      return 1;
    wrist_nbu_frame frame;
    int prc;
    while ((prc = wrist_nbu_framer_pop(framer, &frame)) != WRIST_MORE) {
      if (prc != WRIST_OK || frame.stream != 4)
        continue;
      wrist_gw_reply rep;
      if (wrist_parse_gateway_reply(frame.payload, frame.payload_len, frame.mac,
                                    &rep) == WRIST_OK &&
          rep.kind == WRIST_GW_REPLY_DIAG_BAND) {
        memcpy(p->mac, rep.peer_mac, 6);
        return 0;
      }
    }
  }
  return 1;
}

static int capture_usb(const char *path, wrist_session **session_out,
                       platform *p, long seconds, const uint8_t *expected_mac,
                       const char *expected_sn, wrist_side expected_side) {
  struct termios tty;
  p->fd = open(path, O_RDWR | O_NOCTTY | O_NONBLOCK);
  if (p->fd < 0 || tcgetattr(p->fd, &tty)) {
    perror("open USB serial");
    return 1;
  }
  cfmakeraw(&tty);
  tty.c_cflag |= CLOCAL | CREAD;
  tty.c_cflag &= ~(HUPCL | CRTSCTS);
  cfsetispeed(&tty, B115200);
  cfsetospeed(&tty, B115200);

  wrist_nbu_framer *framer = wrist_nbu_framer_create();
  if (!framer)
    return 1;

  if (tcsetattr(p->fd, TCSANOW, &tty) || probe(p, framer) ||
      (expected_mac && memcmp(p->mac, expected_mac, 6) != 0)) {
    fprintf(stderr, "No matching wired wristband\n");
    wrist_nbu_framer_destroy(framer);
    return 1;
  }

  wrist_session_config cfg;
  memset(&cfg, 0, sizeof(cfg));
  memcpy(cfg.mac, p->mac, 6);
  cfg.link = WRIST_LINK_USB;
  cfg.side = WRIST_SIDE_UNKNOWN;
  cfg.enable_dedup = 1;
  cfg.wrap_usb_tx = 1;
  wrist_session *session = wrist_session_create(&cfg);
  if (!session) {
    wrist_nbu_framer_destroy(framer);
    return 1;
  }
  *session_out = session;

  if (getrandom(&p->token, sizeof(p->token), 0) != (ssize_t)sizeof(p->token)) {
    wrist_nbu_framer_destroy(framer);
    return 1;
  }
  if (!p->token)
    p->token = 1;

  uint8_t hand_v2[24];
  size_t hn = wrist_build_hand_req(hand_v2, sizeof(hand_v2), WRIST_LINK_USB, 2,
                                   p->token, p->mac);
  if (!hn || send_gw_cmd(p, WRIST_GW_STATUS, p->mac) ||
      send_bytes(p, hand_v2, hn)) {
    wrist_nbu_framer_destroy(framer);
    return 1;
  }

  uint64_t start = clock_us(CLOCK_MONOTONIC);
  uint64_t until = start + 2500000ULL, renew = 0;
  int result = 1;

  while (running && clock_us(CLOCK_MONOTONIC) < until) {
    struct pollfd fd = {p->fd, POLLIN, 0};
    int rc = poll(&fd, 1, 50);
    if (rc < 0 && errno == EINTR)
      continue;
    if (rc < 0 || (fd.revents & (POLLERR | POLLHUP | POLLNVAL)))
      goto cleanup;
    uint64_t now = clock_us(CLOCK_MONOTONIC);
    if (fd.revents & POLLIN) {
      uint8_t buf[4096];
      ssize_t count = read(p->fd, buf, sizeof(buf));
      if (count < 0 && (errno == EAGAIN || errno == EINTR))
        continue;
      if (count <= 0 ||
          wrist_nbu_framer_push(framer, buf, (size_t)count) != WRIST_OK)
        goto cleanup;
      wrist_nbu_frame frame;
      int prc;
      while ((prc = wrist_nbu_framer_pop(framer, &frame)) != WRIST_MORE) {
        if (prc != WRIST_OK || memcmp(frame.mac, p->mac, 6) != 0)
          continue;
        if (frame.stream >= 1 && frame.stream <= 3) {
          (void)wrist_session_feed_packet(session, frame.stream, frame.payload,
                                          frame.payload_len, host_clock(), now);
          if (drain_session(session, p) != 0)
            goto cleanup;
        } else {
          handle_control(p, frame.stream, frame.payload, frame.payload_len);
        }
      }
    }
    if (p->failed)
      goto cleanup;
    if (!p->have_hand && !p->fallback && now - start >= 650000ULL) {
      uint8_t hand_v1[24];
      size_t ln = wrist_build_hand_req(hand_v1, sizeof(hand_v1), WRIST_LINK_USB,
                                       1, p->token, p->mac);
      p->fallback = 1;
      if (!ln || send_bytes(p, hand_v1, ln))
        goto cleanup;
    }
    if (!p->ready && p->have_hand && p->have_status) {
      size_t len = strlen(p->status.sn);
      if (!len || (expected_sn && strcmp(p->status.sn, expected_sn) != 0) ||
          p->hand.side == WRIST_SIDE_UNKNOWN ||
          (expected_side && expected_side != (wrist_side)p->hand.side))
        goto cleanup;
      wrist_session_reset(session);
      p->side = p->hand.side == WRIST_SIDE_LEFT ? "left" : "right";
      memset(p->masked, '*', len - 4U);
      memcpy(p->masked + len - 4U, p->status.sn + len - 4U, 5U);
      p->identity = p->masked;
      fprintf(stderr, "SN=%s side=%s ID=%u firmware=%s ", p->identity, p->side,
              (unsigned)p->hand.hand_id, p->status.firmware);
      if (p->hand.hand_code < 0)
        fprintf(stderr, "legacy\n");
      else
        fprintf(stderr, "code=0x%02X\n", (unsigned)p->hand.hand_code);
      if (send_gw_cmd(p, WRIST_GW_CLAIM, p->mac))
        goto cleanup;
      p->ready = 1;
      p->last_emg = p->last_imu = now;
      until = now + (uint64_t)seconds * 1000000ULL;
      renew = now + 4000000ULL;
    }
    if (p->ready &&
        (now >= p->last_emg + 3000000ULL || now >= p->last_imu + 3000000ULL)) {
      fprintf(stderr, "No %s samples for 3 seconds\n",
              now >= p->last_emg + 3000000ULL ? "EMG" : "IMU");
      goto cleanup;
    }
    if (p->ready && now >= renew) {
      if (send_gw_cmd(p, WRIST_GW_DISCOVER, p->mac))
        goto cleanup;
      renew = now + 4000000ULL;
    }
  }
  result = p->ready ? 0 : 1;

cleanup:
  if (p->ready && send_gw_cmd(p, WRIST_GW_RELEASE, p->mac))
    result = 1;
  if (result)
    fprintf(stderr,
            "USB session failed. Check serial number, side, firmware and cable.\n");
  wrist_nbu_framer_destroy(framer);
  return result;
}

static int capture_udp(wrist_session *session, platform *p,
                       const uint8_t target_mac[6], uint64_t deadline) {
  int ports[4] = {3399, 3333, 3334, 3340};
  struct pollfd fds[4];
  memset(fds, 0, sizeof(fds));
  for (unsigned i = 0; i < 4; i++)
    fds[i].fd = -1;
  int result = 1;
  struct in_addr owner;
  memset(&owner, 0, sizeof(owner));
  uint64_t leased = 0;

  for (unsigned i = 0; i < 4; i++) {
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0)
      goto cleanup;
    fds[i].fd = fd;
    fds[i].events = POLLIN;
    struct sockaddr_in bind_addr;
    memset(&bind_addr, 0, sizeof(bind_addr));
    bind_addr.sin_family = AF_INET;
    bind_addr.sin_port = htons((uint16_t)ports[i]);
    bind_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(fd, (struct sockaddr *)&bind_addr, sizeof(bind_addr)) < 0) {
      perror("bind UDP");
      goto cleanup;
    }
  }

  while (running && clock_us(CLOCK_MONOTONIC) < deadline) {
    int rc = poll(fds, 4, 100);
    if (rc < 0) {
      if (errno == EINTR)
        continue;
      goto cleanup;
    }
    for (unsigned i = 0; i < 4; i++) {
      if (!(fds[i].revents & POLLIN))
        continue;
      uint8_t bytes[4097];
      struct sockaddr_in peer;
      socklen_t size = sizeof(peer);
      ssize_t n = recvfrom(fds[i].fd, bytes, sizeof(bytes), 0,
                           (struct sockaddr *)&peer, &size);
      if (n <= 0 || n > 4096)
        continue;
      uint64_t now = clock_us(CLOCK_MONOTONIC);
      int64_t host = host_clock();
      if (i == 0) {
        uint8_t ann_mac[6];
        if (wrist_parse_wifi_announce(bytes, (size_t)n, ann_mac) != WRIST_OK ||
            memcmp(ann_mac, target_mac, 6) != 0)
          continue;
        if (peer.sin_addr.s_addr != owner.s_addr || now - leased > 6000000ULL) {
          wrist_session_reset(session);
          p->emitted_emg = p->emitted_imu = 0;
          owner = peer.sin_addr;
        }
        leased = now;
        (void)sendto(fds[i].fd, "EMG_HOST_V1", 11, 0,
                     (struct sockaddr *)&peer, size);
      } else if (peer.sin_addr.s_addr == owner.s_addr &&
                 now - leased <= 6000000ULL) {
        if (i == 3) {
          p->fd = fds[i].fd;
          p->sync_peer = peer;
        }
        (void)wrist_session_feed_packet(session, (uint8_t)(i == 3 ? 3 : i),
                                        bytes, (size_t)n, host, now);
        (void)drain_session(session, p);
      }
    }
  }
  result = 0;

cleanup:
  for (unsigned i = 0; i < 4; i++)
    if (fds[i].fd >= 0)
      close(fds[i].fd);
  p->fd = -1;
  return result;
}

static int valid_sn(const char *sn) {
  if (strlen(sn) != 11 || strncmp(sn, "02", 2) != 0)
    return 0;
  for (size_t i = 0; i < 11; ++i)
    if (sn[i] < '0' || sn[i] > '9')
      return 0;
  const int week = (sn[4] - '0') * 10 + (sn[5] - '0');
  return week >= 1 && week <= 53 && memcmp(sn + 6, "00000", 5) != 0;
}

int main(int argc, char **argv) {
  int usb = argc >= 2 && strcmp(argv[1], "usb") == 0;
  int compat = argc == 7;
  if ((!compat && (!usb || argc < 3 || argc > 5)) ||
      (compat && !usb && strcmp(argv[1], "wifi") != 0)) {
    fprintf(stderr, "Usage: wrist_capture usb PORT [SECONDS [left|right]]\n");
    return 2;
  }
  uint8_t mac[6] = {0};
  if (compat && (!valid_sn(argv[6]) || !mac_parse(argv[3], mac)))
    return 2;
  const char *duration = compat ? argv[4] : argc >= 4 ? argv[3] : "10";
  char *end = NULL;
  long seconds = strtol(duration, &end, 10);
  if (seconds <= 0 || seconds > 86400 || *end)
    return 2;
  const char *label = compat ? argv[5] : argc == 5 ? argv[4] : NULL;
  wrist_side side = WRIST_SIDE_UNKNOWN;
  if (label) {
    if (strcmp(label, "left") == 0)
      side = WRIST_SIDE_LEFT;
    else if (strcmp(label, "right") == 0)
      side = WRIST_SIDE_RIGHT;
    else
      return 2;
  }

  platform p;
  memset(&p, 0, sizeof(p));
  p.fd = -1;
  p.usb = usb;
  p.side = label;
  wrist_session *session = NULL;
  if (!usb) {
    snprintf(p.masked, sizeof(p.masked), "*******%s", argv[6] + 7);
    p.identity = p.masked;
    wrist_session_config cfg;
    memset(&cfg, 0, sizeof(cfg));
    memcpy(cfg.mac, mac, 6);
    cfg.link = WRIST_LINK_WIFI;
    cfg.side = (uint8_t)side;
    cfg.enable_dedup = 1;
    session = wrist_session_create(&cfg);
    if (!session)
      return 2;
  }

  signal(SIGINT, stop);
  signal(SIGTERM, stop);
  setvbuf(stdout, NULL, _IOFBF, 1024 * 1024);
  uint64_t deadline =
      clock_us(CLOCK_MONOTONIC) + (uint64_t)seconds * 1000000ULL;
  int result = p.usb ? capture_usb(argv[2], &session, &p, seconds,
                                   compat ? mac : NULL,
                                   compat ? argv[6] : NULL, side)
                     : capture_udp(session, &p, mac, deadline);
  if (p.fd >= 0)
    close(p.fd);

  wrist_session_stats st;
  memset(&st, 0, sizeof(st));
  if (session) {
    (void)wrist_session_get_stats(session, &st);
    wrist_session_destroy(session);
  }
  fprintf(stderr,
          "emg=%llu imu=%llu errors=%llu duplicates=%llu "
          "gap_observations=%llu/%llu\n",
          (unsigned long long)st.emg_samples,
          (unsigned long long)st.imu_samples,
          (unsigned long long)st.decode_errors,
          (unsigned long long)st.duplicates,
          (unsigned long long)st.emg_gaps,
          (unsigned long long)st.imu_gaps);
  if (fflush(stdout) || ferror(stdout)) {
    fprintf(stderr, "CSV output failed\n");
    return 1;
  }
  if (!p.emitted_emg || !p.emitted_imu) {
    fprintf(stderr, "No complete dual-stream capture in final session\n");
    return 1;
  }
  return result;
}
