/* Copyright (c) 2026 QuanuX. SPDX-License-Identifier: AGPL-3.0-only */
#ifndef HIVEDB_GEOMETRY_H
#define HIVEDB_GEOMETRY_H
#include <hivedb/plugin.h>

#define HIVEDB_NEAREST_VALUES_V1 "ticks.nearest_values.v1"
#define HIVEDB_GEOMETRY_MAX_DIMENSIONS_V1 64u
#define HIVEDB_GEOMETRY_MAX_MATCHES_V1 32u

/* A vector is a contiguous window of native tick values in arrival order.
 * All ticks must satisfy both inclusive cutoffs. Zero-initialize unused slots.
 * dimensions and k are positive and bounded by the constants above. */
typedef struct hivedb_nearest_query_v1 {
  int64_t exchange_ns;
  uint64_t known_through;
  uint32_t dimensions, k;
  int64_t values[HIVEDB_GEOMETRY_MAX_DIMENSIONS_V1];
} hivedb_nearest_query_v1;

/* Exact squared L2 distance in three unsigned words, most significant first.
 * Each result identifies a window by inclusive arrival sequence numbers. */
typedef struct hivedb_neighbor_v1 {
  uint64_t distance_high, distance_middle, distance_low;
  uint64_t first_seq, last_seq;
} hivedb_neighbor_v1;

/* Ascending squared distance, then earliest first_seq. No matches returns
 * HIVEDB_PLUGIN_EMPTY. A successful result has 1..k valid entries. */
typedef struct hivedb_nearest_result_v1 {
  uint64_t count;
  hivedb_neighbor_v1 matches[HIVEDB_GEOMETRY_MAX_MATCHES_V1];
} hivedb_nearest_result_v1;
#endif
