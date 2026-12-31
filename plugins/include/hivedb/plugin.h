/* Copyright (c) 2026 QuanuX. SPDX-License-Identifier: AGPL-3.0-only */
#ifndef HIVEDB_PLUGIN_H
#define HIVEDB_PLUGIN_H
#include <stdint.h>
#if defined(_WIN32)
#define HIVEDB_PLUGIN_EXPORT __declspec(dllexport)
#define HIVEDB_PLUGIN_CALL __cdecl
#else
#define HIVEDB_PLUGIN_EXPORT __attribute__((visibility("default")))
#define HIVEDB_PLUGIN_CALL
#endif
#ifdef __cplusplus
extern "C" {
#endif

#define HIVEDB_PLUGIN_ABI_V1 1u
#define HIVEDB_PLUGIN_CORE_V010 0x00000100u
#define HIVEDB_PLUGIN_READ_ONLY 1u
#define HIVEDB_PLUGIN_D01 1u
#define HIVEDB_PLUGIN_D02 2u
#define HIVEDB_AS_OF_V1 "ticks.as_of.v1"
#define HIVEDB_OHLC_V1 "ticks.ohlc.v1"
#define HIVEDB_PLUGIN_OK 0
#define HIVEDB_PLUGIN_EMPTY 1
#define HIVEDB_PLUGIN_ERROR 2

typedef struct hivedb_plugin_tick_v1 {
  uint64_t arrival_seq;
  int64_t ingress_ns, exchange_ns, value;
} hivedb_plugin_tick_v1;

/* Borrowed, immutable until destroy returns. format is 1 (D01) or 2 (D02). */
typedef struct hivedb_plugin_snapshot_v1 {
  uint32_t size, format;
  uint64_t stream, epoch, file_id, generation;
  uint8_t root[32];
  uint64_t count;
  const hivedb_plugin_tick_v1 *rows;
} hivedb_plugin_snapshot_v1;

/* Both cutoffs are inclusive. UINT64_MAX disables the age limit.
 * On success return a single hivedb_plugin_tick_v1. */
typedef struct hivedb_as_of_query_v1 {
  int64_t exchange_ns;
  uint64_t known_through, max_age_ns;
} hivedb_as_of_query_v1;

/* Inclusive exchange window and arrival cutoff. Open and close are ordered
 * by (exchange_ns, arrival_seq). */
typedef struct hivedb_ohlc_query_v1 {
  int64_t first_ns, last_ns;
  uint64_t known_through;
} hivedb_ohlc_query_v1;
typedef struct hivedb_ohlc_result_v1 {
  int64_t open, high, low, close;
  uint64_t count;
} hivedb_ohlc_result_v1;

/* One capability per module. All callbacks are synchronous, never throw, and
 * must not retain request or result pointers. Invoke may run concurrently.
 * A non-null context is destroyed exactly once, including on a failed create.
 * The host provides buffers of the exact declared sizes. Use memcpy for I/O. */
typedef struct hivedb_plugin_descriptor_v1 {
  uint32_t size, abi, core, flags, formats, request_size, result_size, reserved;
  char capability[64], provider[64];
  int32_t(HIVEDB_PLUGIN_CALL *create)(const hivedb_plugin_snapshot_v1 *, void **);
  int32_t(HIVEDB_PLUGIN_CALL *invoke)(void *, const void *, void *);
  void(HIVEDB_PLUGIN_CALL *destroy)(void *);
} hivedb_plugin_descriptor_v1;

typedef const hivedb_plugin_descriptor_v1 *(HIVEDB_PLUGIN_CALL *hivedb_plugin_entry_v1)(void);
/* Export hivedb_plugin_query_v1 with this signature and static storage.
 * Prefix the definition with HIVEDB_PLUGIN_EXPORT (and extern "C" in C++). */
#ifdef __cplusplus
}
#endif
#endif
