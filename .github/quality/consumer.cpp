// Copyright (c) 2026 QuanuX
// SPDX-License-Identifier: AGPL-3.0-only
#include <hivedb/plugin.h>
#include <hivedb/write_plugin.h>
#include <hivedb/geometry.h>
#include <type_traits>
static_assert(HIVEDB_PLUGIN_ABI_V1 == 1 && HIVEDB_WRITE_ABI_V1 == 1);
static_assert(std::is_standard_layout_v<hivedb_plugin_descriptor_v1>);
static_assert(std::is_standard_layout_v<hivedb_write_descriptor_v1>);
int main() { return sizeof(hivedb_plugin_tick_v1) == 32 ? 0 : 1; }
