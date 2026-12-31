/** @file wrist_sdk.h
 * @brief NeuralBand C99 core SDK public ABI (opaque handles + Pull/Drain).
 *
 * Applications own transport I/O (serial, BLE, UDP) and clocks.
 * Each handle (wrist_session / wrist_nbu_framer) is single-threaded:
 * do not invoke methods on the same handle concurrently from multiple threads.
 */
#ifndef WRIST_SDK_H
#define WRIST_SDK_H

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32)
#  if defined(WRIST_SDK_STATIC)
#    define WRIST_API
#  elif defined(WRIST_SDK_BUILDING)
#    define WRIST_API __declspec(dllexport)
#  else
#    define WRIST_API __declspec(dllimport)
#  endif
#else
#  if defined(__GNUC__) || defined(__clang__)
#    define WRIST_API __attribute__((visibility("default")))
#  else
#    define WRIST_API
#  endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define WRIST_SDK_VERSION "0.5.0"
#define WRIST_ABI_VERSION 0x000500u

#define WRIST_MAX_EMG 64u
#define WRIST_MAX_IMU 24u
#define WRIST_MAX_NBU_PAYLOAD 1408u
#define WRIST_MAX_TX_PAYLOAD 1044u

/* Sample flags bitmask (wrist_emg_sample.flags / wrist_imu_sample.flags). */
#define WRIST_FLAG_GAP_BEFORE  0x01u
#define WRIST_FLAG_BLOCK_START 0x02u
#define WRIST_FLAG_TIME_VALID  0x04u

/** @brief Function return codes. */
typedef enum {
  WRIST_OK = 0,
  WRIST_MORE = 1,
  WRIST_NOT_READY = 2,
  WRIST_INVALID = -1,
  WRIST_CAPACITY = -2,
  WRIST_IO = -3,
  WRIST_EXPIRED = -4
} wrist_result;

/** @brief Left/right hand assignment. */
typedef enum {
  WRIST_SIDE_UNKNOWN = 0,
  WRIST_SIDE_LEFT = 1,
  WRIST_SIDE_RIGHT = 2
} wrist_side;

/** @brief Physical transport link type. */
typedef enum {
  WRIST_LINK_USB = 0,
  WRIST_LINK_WIFI = 1,
  WRIST_LINK_BLE = 2,
  WRIST_LINK_BLE_DONGLE = 3,
  WRIST_LINK_ESP_NOW = 4
} wrist_link;

/** @brief Timestamp alignment source (4-timestamp legacy or Wi-Fi IEEE 1588 PTPv2). */
typedef enum {
  WRIST_TIME_NONE = 0,
  WRIST_TIME_LEGACY_4TS = 1,
  WRIST_TIME_PTP = 2,
  WRIST_TIME_PTP_HOLDOVER = 3
} wrist_time_source;

/** @brief Gateway / USB control command selector for wrist_build_gateway_req. */
typedef enum {
  WRIST_GW_DISCOVER = 0, /* stream 4, empty payload */
  WRIST_GW_MODE     = 1, /* stream 4, read-only DGM1 mode query */
  WRIST_GW_PAIRING  = 2, /* stream 4, read-only BLP1 pairing query */
  WRIST_GW_BLE_INFO = 3, /* stream 4, BLEI info query */
  WRIST_GW_CLAIM    = 4, /* stream 7, {1, 1} claim session */
  WRIST_GW_RELEASE  = 5, /* stream 7, {1, 2} release session */
  WRIST_GW_STATUS   = 6  /* stream 10, {1, 1} 69-byte status query */
} wrist_gw_cmd;

/** @brief Parsed stream-4 gateway/diagnostic reply kind. */
typedef enum {
  WRIST_GW_REPLY_NONE         = 0,
  WRIST_GW_REPLY_MODE         = 1,
  WRIST_GW_REPLY_PAIRING      = 2,
  WRIST_GW_REPLY_BLE_INFO     = 3,
  WRIST_GW_REPLY_DIAG_BAND    = 4,
  WRIST_GW_REPLY_DIAG_GATEWAY = 5
} wrist_gw_reply_kind;

/** @brief Opaque per-device session state. */
typedef struct wrist_session wrist_session;

/** @brief Opaque NBU1 serial stream framer (not bound to a single MAC). */
typedef struct wrist_nbu_framer wrist_nbu_framer;

/** @brief Session creation configuration (explicitly padded POD). */
typedef struct {
  uint8_t  mac[6];
  uint8_t  link;             /* wrist_link */
  uint8_t  side;             /* wrist_side */
  uint8_t  enable_reorder;   /* 1: EMG u16 reorder + overlap trim, IMU stale drop */
  uint8_t  enable_nack;      /* 1: generate 8B NACK on EMG gaps (requires reorder) */
  uint8_t  enable_dedup;     /* 1: suppress duplicate samples in non-reorder mode */
  uint8_t  wrap_usb_tx;      /* 1: wrap pop_tx replies in NBC1 frames using mac */
  uint8_t  ble_imu_version;  /* 0: any valid IMU version; 10 or 11: enforce BLE INFO */
  uint8_t  reserved[3];
  int64_t  epoch_offset_us;  /* host_us - monotonic_us anchor when has_epoch_offset=1 */
  uint8_t  has_epoch_offset; /* 1: derive wall clock from monotonic_us + epoch_offset_us */
  uint8_t  reserved2[7];
} wrist_session_config;

/** @brief Decoded EMG sample (96 bytes, 8-byte aligned, no implicit padding). */
typedef struct {
  uint16_t seq;
  uint8_t  flags;        /* WRIST_FLAG_* */
  uint8_t  time_source;  /* wrist_time_source */
  uint32_t device_us;
  int64_t  host_us;
  int64_t  sync_rtt_us;  /* -1 if unavailable */
  int32_t  counts[16];
  uint8_t  status[6];
  uint8_t  reserved[2];
} wrist_emg_sample;

/** @brief Decoded IMU sample (72 bytes, 8-byte aligned, no implicit padding). */
typedef struct {
  uint16_t packet_seq;
  uint8_t  index;
  uint8_t  time_flags;
  uint8_t  flags;        /* WRIST_FLAG_* */
  uint8_t  time_source;  /* wrist_time_source */
  uint8_t  heading_unc_deg;
  uint8_t  mag_gain8;
  uint32_t device_us;
  uint32_t mag_device_us;
  int64_t  host_us;
  int64_t  sync_rtt_us;     /* -1 if unavailable */
  int16_t  axes[9];
  int16_t  q15[4];
  uint8_t  reserved[2];
  int32_t  battery_mv;      /* -1 if unavailable */
  int32_t  battery_pct_x10; /* -1 if unavailable (0..1000 => 0.0%..100.0%) */
  uint8_t  reserved2[4];
} wrist_imu_sample;

/** @brief Session runtime statistics (96 bytes, 8-byte aligned). */
typedef struct {
  uint64_t emg_samples;
  uint64_t imu_samples;
  uint64_t decode_errors;
  uint64_t duplicates;
  uint64_t emg_gaps;
  uint64_t imu_gaps;
  uint64_t sync_accepted;
  uint64_t nacks_sent;
  int64_t  sync_rtt_us;       /* -1 if never synced */
  uint32_t queued_emg;
  uint32_t queued_imu;
  uint32_t queued_tx;
  uint32_t waiting_emg_blocks;
  uint8_t  sync_valid;
  uint8_t  time_source;       /* wrist_time_source */
  uint8_t  reserved[6];
} wrist_session_stats;

/** @brief One framed NBU1 message popped from wrist_nbu_framer (1432 bytes). */
typedef struct {
  uint8_t  stream;
  uint8_t  version;
  uint8_t  mac[6];
  uint16_t payload_len;
  uint16_t header_seq;
  uint32_t header_extra;
  uint64_t header_ts;
  uint8_t  payload[WRIST_MAX_NBU_PAYLOAD];
} wrist_nbu_frame;

/** @brief Parsed 69-byte USB status reply (stream 10, op 1). */
typedef struct {
  char     sn[12];
  char     firmware[33];
  uint8_t  flags;
  uint8_t  emg_ready;
  uint8_t  imu_ready;
  uint8_t  vbus;
  uint8_t  hand_code_stored;
  uint8_t  reserved[2];
  int32_t  battery_mv; /* -1 if unavailable */
} wrist_status;

/** @brief Parsed hand identity reply (USB, Wi-Fi, BLE, Dongle). */
typedef struct {
  uint8_t  side;        /* wrist_side */
  uint8_t  hand_id;     /* 3=left, 4=right, 0=unassigned, 255=invalid */
  uint8_t  version;     /* 1 or 2 */
  uint8_t  has_factory; /* 1 if factory_mac is populated */
  int32_t  hand_code;   /* 0x1c, 0x89, 0, or -1 for v1/legacy */
  uint8_t  factory_mac[6];
  uint8_t  reserved[2];
} wrist_hand;

/** @brief Parsed 48-byte BLE INFO characteristic / BLI1 payload. */
typedef struct {
  uint32_t sample_rate_hz;
  uint32_t epoch;
  uint16_t mtu;
  uint16_t max_octets;
  uint16_t max_tx_us;
  uint16_t reserved_u16;
  uint8_t  phy;
  uint8_t  flags;
  uint8_t  channels;
  uint8_t  imu_version;
  uint8_t  ready;       /* 1 if WRIST_OK, 0 if WRIST_NOT_READY */
  uint8_t  reserved[3];
} wrist_ble_info_data;

/** @brief Parsed stream-4 gateway / diagnostic reply. */
typedef struct {
  uint8_t  kind;           /* wrist_gw_reply_kind */
  uint8_t  mode;           /* DGM1: 1=ble_dongle, 2=esp_now */
  uint8_t  status;         /* DGM1 body[9] or BLP1 body[8] */
  uint8_t  reserved;
  uint32_t token;          /* echoed token for DGM1 / BLP1 / BLI1 */
  uint8_t  gateway_mac[6]; /* gateway MAC */
  uint8_t  peer_mac[6];    /* wristband MAC */
  int32_t  ble_info_rc;    /* BLI1: WRIST_OK / WRIST_NOT_READY / WRIST_INVALID */
  wrist_ble_info_data ble_info;
} wrist_gw_reply;

/* ---- Version (2) ---- */

WRIST_API uint32_t wrist_abi_version(void);
WRIST_API const char *wrist_sdk_version(void);

/* ---- Session (12) ---- */

WRIST_API wrist_session *wrist_session_create(const wrist_session_config *cfg);
WRIST_API void wrist_session_destroy(wrist_session *s);
WRIST_API void wrist_session_reset(wrist_session *s);
WRIST_API int wrist_session_set_ble_version(wrist_session *s,
                                            uint8_t imu_version);
WRIST_API int wrist_session_set_sync_anchor(wrist_session *s,
                                            int64_t epoch_offset_us);
WRIST_API int wrist_session_feed_packet(wrist_session *s, uint8_t stream,
                                        const uint8_t *payload, size_t len,
                                        int64_t host_us, uint64_t monotonic_us);
WRIST_API int wrist_session_feed_ble(wrist_session *s, uint8_t stream,
                                     const uint8_t *data, size_t len,
                                     int64_t host_us, uint64_t monotonic_us);
WRIST_API int wrist_session_flush(wrist_session *s, uint64_t monotonic_us);
WRIST_API size_t wrist_session_drain_emg(wrist_session *s,
                                         wrist_emg_sample *out, size_t cap);
WRIST_API size_t wrist_session_drain_imu(wrist_session *s,
                                         wrist_imu_sample *out, size_t cap);
WRIST_API size_t wrist_session_pop_tx(wrist_session *s, uint8_t *stream_out,
                                      uint8_t *buf, size_t cap);
WRIST_API int wrist_session_get_stats(const wrist_session *s,
                                      wrist_session_stats *out);

/* ---- NBU1 Stream Framer (5) ---- */

WRIST_API wrist_nbu_framer *wrist_nbu_framer_create(void);
WRIST_API void wrist_nbu_framer_destroy(wrist_nbu_framer *f);
WRIST_API void wrist_nbu_framer_reset(wrist_nbu_framer *f);
WRIST_API int wrist_nbu_framer_push(wrist_nbu_framer *f, const uint8_t *bytes,
                                    size_t len);
/** @brief Pop next complete NBU1 frame.
 * Returns WRIST_OK on frame, WRIST_MORE if incomplete, WRIST_INVALID if a
 * malformed NBU1 header was skipped (caller may keep looping until WRIST_MORE).
 * Pass out == NULL to query whether unconsumed bytes remain (WRIST_MORE if
 * non-empty, WRIST_OK if empty).
 */
WRIST_API int wrist_nbu_framer_pop(wrist_nbu_framer *f, wrist_nbu_frame *out);

/* ---- Stateless Control Builders & Parsers (9) ---- */

WRIST_API size_t wrist_build_nbc1(uint8_t *out, size_t cap, uint8_t stream,
                                  const uint8_t mac[6], const uint8_t *payload,
                                  size_t len);
WRIST_API size_t wrist_build_hand_req(uint8_t *out, size_t cap, uint8_t link,
                                      uint8_t version, uint32_t token,
                                      const uint8_t mac[6]);
WRIST_API size_t wrist_build_gateway_req(uint8_t *out, size_t cap, uint8_t cmd,
                                         uint32_t token, const uint8_t mac[6]);
WRIST_API int wrist_parse_status(const uint8_t *body, size_t len,
                                 const uint8_t mac[6], wrist_status *out);
WRIST_API int wrist_parse_hand_reply(uint8_t link, uint8_t expected_version,
                                     uint32_t token, const uint8_t *data,
                                     size_t len, const uint8_t expected_mac[6],
                                     wrist_hand *out);
WRIST_API int wrist_parse_ble_info(const uint8_t *bytes, size_t len,
                                   wrist_ble_info_data *out);
WRIST_API int wrist_parse_gateway_reply(const uint8_t *body, size_t len,
                                        const uint8_t src_mac[6],
                                        wrist_gw_reply *out);
WRIST_API int wrist_parse_wifi_announce(const uint8_t *bytes, size_t len,
                                        uint8_t mac_out[6]);
WRIST_API int wrist_parse_wifi_ctrl(const uint8_t *bytes, size_t len,
                                    uint8_t *stream_out,
                                    size_t *payload_offset_out);

/* ---- Offline Decode & Unit Conversion (6) ---- */

WRIST_API int wrist_decode_emg(const uint8_t *bytes, size_t len, int compact,
                               wrist_emg_sample *out, size_t cap,
                               size_t *count);
WRIST_API int wrist_decode_imu(const uint8_t *bytes, size_t len,
                               wrist_imu_sample *out, size_t cap,
                               size_t *count);
WRIST_API unsigned wrist_electrode(unsigned column);
WRIST_API int wrist_reorder_by_electrode(const int32_t in_ch[16],
                                         int32_t out_s[16]);
WRIST_API double wrist_emg_uv(int32_t counts);
WRIST_API int wrist_imu_si(const int16_t axes[9], double out[9]);

#ifdef __cplusplus
}
#endif

#endif /* WRIST_SDK_H */
