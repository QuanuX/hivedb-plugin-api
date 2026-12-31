/* Copyright (c) 2026 QuanuX. SPDX-License-Identifier: AGPL-3.0-only */
#ifndef HIVEDB_WRITE_PLUGIN_H
#define HIVEDB_WRITE_PLUGIN_H
#include <hivedb/plugin.h>

#ifdef __cplusplus
extern "C" {
#endif
#define HIVEDB_WRITE_ABI_V1 1u
#define HIVEDB_ADMISSION_V1 "ticks.admission.v1"
#define HIVEDB_DISPATCH_V1 "ticks.dispatch.v1"

#define HIVEDB_ACCEPT_BATCH 1
#define HIVEDB_REJECT_BATCH 2
#define HIVEDB_SERIAL_COPIES 3
#define HIVEDB_PARALLEL_COPIES 4

/* A pre-publication view. A provider never owns the input or a file handle.
 * copies counts acknowledged data targets, excluding the intent journal. */
typedef struct hivedb_write_batch_v1 {
  uint32_t size, copies;
  uint64_t stream, epoch, file_id, generation, last_seq, request_id, count;
  uint8_t parent_root[32];
  const hivedb_plugin_tick_v1 *rows;
} hivedb_write_batch_v1;

/* Stateless, synchronous policy. Return only the two decisions defined for
 * the selected operation. Exceptions and retained pointers are forbidden. */
typedef struct hivedb_write_descriptor_v1 {
  uint32_t size, abi, core, format, batch_size, tick_size, reserved[2];
  char capability[64], provider[64];
  int32_t(HIVEDB_PLUGIN_CALL *decide)(const hivedb_write_batch_v1 *);
} hivedb_write_descriptor_v1;

typedef const hivedb_write_descriptor_v1 *(HIVEDB_PLUGIN_CALL *hivedb_write_entry_v1)(void);
/* Export hivedb_write_query_v1 with C linkage and static descriptor storage. */
#ifdef __cplusplus
}
#endif
#endif
