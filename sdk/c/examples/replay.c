/* Replay a synthetic NBU1 hex file, one complete frame per line. */
#include "wrist_sdk.h"
#include <stdio.h>
#include <string.h>

static int digit(char c) {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  return -1;
}

static void drain_all(wrist_session *session) {
  wrist_emg_sample emg_buf[64];
  wrist_imu_sample imu_buf[24];
  size_t n;
  while ((n = wrist_session_drain_emg(session, emg_buf, 64)) > 0) {
    for (size_t i = 0; i < n; i++) {
      const wrist_emg_sample *s = &emg_buf[i];
      printf("EMG,%u,%lu,%ld,%.8f\n", (unsigned)s->seq,
             (unsigned long)s->device_us, (long)s->counts[0],
             wrist_emg_uv(s->counts[0]));
    }
  }
  while ((n = wrist_session_drain_imu(session, imu_buf, 24)) > 0) {
    for (size_t i = 0; i < n; i++) {
      const wrist_imu_sample *s = &imu_buf[i];
      double si[9];
      wrist_imu_si(s->axes, si);
      printf("IMU,%u,%lu,%d,%.8f,%d,%d,%d,%d\n", (unsigned)s->packet_seq,
             (unsigned long)s->device_us, (int)s->axes[0], si[0],
             (int)s->q15[0], (int)s->q15[1], (int)s->q15[2], (int)s->q15[3]);
    }
  }
}

static int replay(FILE *file) {
  wrist_nbu_framer *framer = wrist_nbu_framer_create();
  wrist_session *session = NULL;
  if (!framer)
    return 1;

  uint8_t packet[1436];
  char line[2 * sizeof(packet) + 3];
  uint8_t expected_mac[6];
  int opened = 0;
  int rc = 1;

  while (fgets(line, sizeof(line), file)) {
    size_t len = strcspn(line, "\r\n");
    if ((len & 1U) || len < 56U || len > 2U * sizeof(packet))
      goto cleanup;
    for (size_t i = 0; i < len / 2U; i++) {
      int hi = digit(line[2U * i]), lo = digit(line[2U * i + 1U]);
      if (hi < 0 || lo < 0)
        goto cleanup;
      packet[i] = (uint8_t)(hi * 16 + lo);
    }
    if (wrist_nbu_framer_push(framer, packet, len / 2U) != WRIST_OK)
      goto cleanup;

    wrist_nbu_frame frame;
    int pop_rc = wrist_nbu_framer_pop(framer, &frame);
    if (pop_rc != WRIST_OK || (frame.stream != 1 && frame.stream != 2) ||
        wrist_nbu_framer_pop(framer, NULL) != WRIST_OK)
      goto cleanup;

    if (!opened) {
      wrist_session_config cfg;
      memset(&cfg, 0, sizeof(cfg));
      memcpy(cfg.mac, frame.mac, 6);
      cfg.link = WRIST_LINK_USB;
      cfg.side = WRIST_SIDE_UNKNOWN;
      session = wrist_session_create(&cfg);
      if (!session)
        goto cleanup;
      memcpy(expected_mac, frame.mac, 6);
      opened = 1;
    } else if (memcmp(expected_mac, frame.mac, 6) != 0) {
      goto cleanup;
    }

    if (wrist_session_feed_packet(session, frame.stream, frame.payload,
                                  frame.payload_len, 0, 0) != WRIST_OK)
      goto cleanup;
    drain_all(session);
  }

  if (!opened || ferror(file) || fflush(stdout) || ferror(stdout))
    goto cleanup;

  wrist_session_stats st;
  if (wrist_session_get_stats(session, &st) != WRIST_OK)
    goto cleanup;
  fprintf(stderr, "EMG %llu / IMU %llu samples\n",
          (unsigned long long)st.emg_samples,
          (unsigned long long)st.imu_samples);
  rc = 0;

cleanup:
  wrist_session_destroy(session);
  wrist_nbu_framer_destroy(framer);
  return rc;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: wrist_replay session-01.hex\n");
    return 2;
  }
  FILE *file = fopen(argv[1], "r");
  if (!file) {
    perror("open sample");
    return 1;
  }
  int rc = replay(file);
  fclose(file);
  if (rc)
    fprintf(stderr, "Replay failed. Check the hex frames and output.\n");
  return rc;
}
