<div align="center">
  <a href="https://quanux.org/HiveDB"><img src="assets/hivedb-hero-terminal.svg" width="100%" alt="QuanuX HiveDB · Plugin SDK · Define how a host and provider agree."></a>
  <img src="assets/hivedb-pillars-matrix.svg" width="100%" alt="Descriptor · ABI v1 · Declare the provider → Contract · ticks.ohlc.v1 · Name the requested operation → Boundary · Read only · Borrow verified rows">
  <img src="assets/hivedb-formal-specs.svg" width="100%" alt="HiveDBPluginApi · HiveDB::plugin_api · CMake 3.31+   /   POSIX">
</div>

<div align="center">

# QuanuX HiveDB · Plugin SDK

**What does a module promise its host?**

[Worked example](#worked-example) · [Install](#rolling-install) · [Build from source](#build-from-source) · [HiveDB core](https://github.com/QuanuX/HiveDB) · [Downloads](https://quanux.org/HiveDB#install)

</div>

A host can change the implementation of one capability while keeping its caller and stored data stable. The SDK defines the C structures, status values and entry points on both sides of that exchange.

## Worked example

Consider adding `ticks.ohlc.v1`. The host reads the descriptor from `hivedb_plugin_query_v1`, checks the ABI, supported format and query and result sizes, then creates a context over the verified snapshot. When no tick is visible, the provider returns `HIVEDB_PLUGIN_EMPTY`. A writer dispatch policy uses a separate entry point, `hivedb_write_query_v1`.

[Read descriptors](plugins/include/hivedb/plugin.h) · [Write descriptors](plugins/include/hivedb/write_plugin.h) · [Geometry](plugins/include/hivedb/geometry.h)

Give descriptors static storage and export the entry point with C linkage. Honor the lifetime of borrowed inputs and destroy the provider context before unloading. The [closed snapshot helper](plugins/include/hivedb/closed_snapshot.hpp) is optional for C++ consumers.

## Rolling install

This selection builds **HiveDBPluginApi 0.2.0** in the HiveDB rolling distribution. The RC4 bundle pairs the 0.2.0 extensions with the 0.1.0 native SDK. On Linux or macOS, provide CMake 3.31+, a C++26 toolchain and the [prerequisites below](#build-from-source).

```sh
conda create -n hivedb --override-channels -c QuanuX/label/rolling hivedb
conda activate hivedb
hive-plugins install --plugin plugin_api
```

The installer includes HiveDB dependencies. Supply external development libraries separately. Use the paths printed by the installer if your prefix or release changes. To select this frozen beta in a fresh environment, use `-c QuanuX/label/beta hivedb=0.2.0rc4` in place of the rolling channel and package above.

## Build from source

This component requires no additional packages for C. The optional C++ closed_snapshot.hpp helper requires the HiveDB 0.1.0 SDK. Use `prerequisites` for the installed prefixes separated by semicolons and `prefix` for a new installation directory.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$prefix" -DCMAKE_PREFIX_PATH="$prerequisites"
cmake --build build --parallel
cmake --install build
```

Import the installed target in a project with an existing `review` executable.

```cmake
find_package(HiveDBPluginApi 0.2.0 EXACT CONFIG REQUIRED)
target_link_libraries(review PRIVATE HiveDB::plugin_api)
```

Keep this prefix separate from earlier combined HiveDBPlugins installations. Use a consistent core mode and compatible toolchain across linked packages.

## Ownership and license

**Copyright © 2026 QuanuX.** QuanuX develops and maintains HiveDB and does not accept outside contributions.

QuanuX licenses this component under the [GNU Affero General Public License, version 3 only](LICENSE) (`AGPL-3.0-only`). See [NOTICE](NOTICE) for attribution.
