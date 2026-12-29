# About Vectorscan

A fork of Intel's Hyperscan, modified to run on more platforms. Currently ARM NEON/ASIMD
and Power VSX are 100% functional. ARM SVE2 support is in ongoing with
access to hardware now. More platforms will follow in the future.
Further more, starting 5.4.12 there is now a [SIMDe](https://github.com/simd-everywhere/simde)
port, which can be either used for platforms without official SIMD support,
as SIMDe can emulate SIMD instructions, or as an alternative backend for existing architectures,
for reference and comparison purposes.

Vectorscan will follow Intel's API and internal algorithms where possible, but will not
hesitate to make code changes where it is thought of giving better performance or better
portability. In addition, the code will be gradually simplified and made more uniform and
all architecture specific -currently Intel- #ifdefs will be removed and abstracted away.

# Why was there a need for a fork?

Originally, the ARM porting was intended to be merged into Intel's own Hyperscan, and relevant 
Pull Requests were made to the project for this reason. Unfortunately, the
PRs were rejected for now and the foreseeable future, thus we have created Vectorscan for
our own multi-architectural and opensource collaborative needs.

The recent license change of Hyperscan makes Vectorscan even more relevant for the FLOSS ecosystem.

# What is Vectorscan/Hyperscan/?

Hyperscan and by extension Vectorscan is a high-performance multiple regex matching library. It follows the
regular expression syntax of the commonly-used libpcre library, but is a
standalone library with its own C API.

Hyperscan/Vectorscan uses hybrid automata techniques to allow simultaneous matching of
large numbers (up to tens of thousands) of regular expressions and for the
matching of regular expressions across streams of data.

Vectorscan is typically used in a DPI library stack, just like Hyperscan.

# License

Vectorscan follows a BSD License like the original Hyperscan (up to 5.4).

Vectorscan continues to be an open source project and we are committed to keep it that way.
See the LICENSE file in the project repository.

## Hyperscan License Change after 5.4

According to
[Accelerate Snort Performance with Hyperscan and Intel Xeon Processors on Public Clouds](https://networkbuilders.intel.com/docs/networkbuilders/accelerate-snort-performance-with-hyperscan-and-intel-xeon-processors-on-public-clouds-1680176363.pdf) versions of Hyperscan later than 5.4 are
going to be closed-source:

> The latest open-source version (BSD-3 license) of Hyperscan on Github is 5.4. Intel conducts continuous internal
> development and delivers new Hyperscan releases under Intel Proprietary License (IPL) beginning from 5.5 for interested
> customers. Please contact authors to learn more about getting new Hyperscan releases.

# Versioning

The `master` branch on Github will always contain the most recent stable release of
Hyperscan. Each version released to `master` goes through QA and testing before
it is released; if you're a user, rather than a developer, this is the version
you should be using.

Further development towards the next release takes place on the `develop`
branch. All PRs are first made against the develop branch and if the pass the [Vectorscan CI](https://buildbot-ci.vectorcamp.gr/#/grid), then they get merged. Similarly with PRs from develop to master.

# Compatibility with Hyperscan

Vectorscan aims to be ABI and API compatible with the last open source version of Intel Hyperscan 5.4.
After careful consideration we decided that we will **NOT** aim to achieving compatibility with later Hyperscan versions 5.5/5.6 that have extended Hyperscan's API.
If keeping up to date with latest API of Hyperscan, you should talk to Intel and get a license to use that.
However, we intend to extend Vectorscan's API with user requested changes or API extensions and improvements that we think are best for the project.

# Installation

## Debian/Ubuntu

On recent Debian/Ubuntu systems, vectorscan should be directly available for installation:

```
$ sudo apt install libvectorscan5
```

Or to install the devel package you can install `libvectorscan-dev` package:

```
$ sudo apt install libvectorscan-dev
```

## openSUSE

On openSUSE, vectorscan is available for installation:

```
$ sudo zypper install libhs5-vectorscan5
```

Or to install the devel package you can install `vectorscan-devel` package:

```
$ sudo zypper install vectorscan-devel
```

For other distributions/OSes please check the [Wiki](https://github.com/VectorCamp/vectorscan/wiki/Installation-from-package)


# Build Instructions

The build system has recently been refactored to be more modular and easier to extend. For that reason,
some small but necessary changes were made that might break compatibility with how Hyperscan was built.

## Install Common Dependencies

### Debian/Ubuntu
In order to build on Debian/Ubuntu make sure you install the following build dependencies

```
$ sudo apt install build-essential cmake ragel pkg-config libsqlite3-dev libpcap-dev
```

If you want to build the documentation you also need to install the following packages:

```
$ sudo apt install python3-breathe doxygen
```

(python3-breathe will pull Python Sphinx as a dependency).

### Fedora
In order to build on Fedora make sure you install the following build dependencies

```
$ sudo dnf install gcc gcc-c++ make cmake ragel boost-devel sqlite-devel glibc-devel \
python3-devel libpcap-devel pcre-devel
```
Then continue with the build instructions as outlined below.

Note: On Fedora vectorscan can be installed via dnf (vectorscan or vectorscan-devel)

### openSUSE
In order to build on openSUSE make sure you install the following build dependencies

```
$ sudo zypper install gcc gcc-c++ make cmake ragel boost-devel sqlite3-devel glibc-devel \
python3-devel libpcap-devel pkg-config
```
Then continue with the build instructions as outlined below.

If you want to build the documentation you also need to install the following packages:

```
$ sudo zypper install python3-breathe doxygen
```

(python3-breathe will pull Python Sphinx as a dependency).

### OpenWrt
Vectorscan has been available since [PR#27382](https://github.com/openwrt/packages/pull/27382) was merged. To build it, use the [OpenWrt Build System](https://openwrt.org/docs/guide-developer/toolchain/install-buildsystem) or download a nightly snapshot.

### Arch Linux
A PKGBUILD for [Vectorscan](https://aur.archlinux.org/packages/vectorscan) is available in the [AUR](https://aur.archlinux.org/)

### Windows MSYS2 (UCRT64, MINGW64, CLANG64)

Assuming you have an MSYS2 UCRT64 environment installed, you need to install the following packages using `pacman`:

```
# pacman -S git mingw-w64-ucrt-x86_64-boost mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-libpcap mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-pcre2 mingw-w64-ucrt-x86_64-pkgconf mingw-w64-ucrt-x86_64-ragel mingw-w64-ucrt-x86_64-sqlite3 
```

Recommended but not necessary is `ccache` if you want to decrease build speed.

```
# pacman -S mingw-w64-ucrt-x86_64-ccache
```

To build documentation you will also need to install doxygen and python3-breathe packages (breathe will also pull Sphinx packages):

```
# pacman -S mingw-w64-ucrt-x86_64-doxygen mingw-w64-ucrt-x86_64-python-breathe
```

For the other MSYS2 environments (MINGW64/CLANG64), you will need to install the appropriate packages:

MINGW64:
```
# pacman -S git mingw-w64-x86_64-boost mingw-w64-x86_64-cmake mingw-w64-x86_64-gcc mingw-w64-x86_64-libpcap mingw-w64-x86_64-ninja mingw-w64-x86_64-pcre2 mingw-w64-x86_64-pkgconf mingw-w64-x86_64-ragel mingw-w64-x86_64-sqlite3 
# pacman -S mingw-w64-x86_64-ccache
# pacman -S mingw-w64-x86_64-doxygen mingw-w64-x86_64-python-breathe
```
CLANG64:
```
# pacman -S git mingw-w64-clang-x86_64-boost mingw-w64-clang-x86_64-cmake mingw-w64-clang-x86_64-clang mingw-w64-clang-x86_64-libpcap mingw-w64-clang-x86_64-ninja mingw-w64-clang-x86_64-pcre2 mingw-w64-clang-x86_64-pkgconf mingw-w64-clang-x86_64-ragel mingw-w64-clang-x86_64-sqlite3
# pacman -S mingw-w64-clang-x86_64-ccache
# pacman -S mingw-w64-clang-x86_64-doxygen mingw-w64-clang-x86_64-python-breathe
```

### Windows MSVC ABI (clang-cl)

Building for the MSVC ABI is supported with `clang-cl` (plain `cl.exe` is not supported), targeting either x64 or ARM64.

Prerequisites:
* Visual Studio (or Build Tools for Visual Studio) with the "Desktop development with C++" workload (and the ARM64 build tools component if targeting ARM64), for the Windows SDK and MSVC runtime/headers.
* LLVM (`clang-cl`; `llvm-nm` and `llvm-objcopy` are also required in `PATH` when `FAT_RUNTIME` is enabled).
* `cmake` (>= 3.18.4), `ninja`, and `ragel` in `PATH`.
* Boost headers (>= 1.57.0, header-only). Extract them under `include/boost` in the source tree, or point CMake to a standalone Boost directory with `-DBOOST_ROOT=...`. Note: if you already have Boost from MSYS2, copy just the `boost/` directory rather than pointing `BOOST_ROOT` at the MSYS2 prefix, otherwise MinGW system headers will get pulled into `clang-cl`'s include path.

Open an **x64 Native Tools Command Prompt** (or **ARM64 Native Tools Command Prompt** for ARM64) so the Windows SDK and MSVC paths are set up, then configure and build with Ninja:

```
cmake -B build -G Ninja ^
  -DCMAKE_C_COMPILER=clang-cl ^
  -DCMAKE_CXX_COMPILER=clang-cl ^
  -DCMAKE_BUILD_TYPE=Release ^
  -DNO_SIMDE_IN_FAT=ON ^
  -DBOOST_ROOT=C:/path/to/boost
cmake --build build
```

A few Windows/MSVC-specific notes:
* `FAT_RUNTIME` defaults to `ON` on x64 and requires `Ninja`, a release build type (`Release`, `RelWithDebInfo`, or `MinSizeRel`), and `-DNO_SIMDE_IN_FAT=ON` (SIMDe is not used in Windows `clang-cl` fat builds). For a `Debug` or single-architecture build, pass `-DFAT_RUNTIME=OFF`.
* On ARM64, `FAT_RUNTIME` defaults to `OFF`; pass `-DFAT_RUNTIME=ON` to build NEON/SVE/SVE2 variants with runtime dispatch. When cross-compiling for ARM64 from an x64 host (using `vcvarsamd64_arm64.bat`), also pass `-DCMAKE_C_COMPILER_TARGET=aarch64-pc-windows-msvc -DCMAKE_CXX_COMPILER_TARGET=aarch64-pc-windows-msvc`.
* `BUILD_UNIT`, `BUILD_TOOLS`, `BUILD_EXAMPLES`, and `BUILD_BENCHMARKS` default to `OFF` on `clang-cl` builds, so only the libraries (`hs.lib` / `hs_runtime.lib`, or DLLs with `-DBUILD_SHARED_LIBS=ON`) are built by default.
* To match static CRT linkage (`/MT`) in your application instead of the default dynamic CRT (`/MD`), pass `-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded`.

### MacOS X (Apple Silicon)
Assuming an existing HomeBrew installation:

```
% brew install boost cmake gcc libpcap pkg-config ragel sqlite doxygen
```

## Configure & build

In order to configure with `cmake` first create and cd into a build directory:

```
$ mkdir build
$ cd build
```

Then call `cmake` from inside the `build` directory:

```
$ cmake ../
```

Common options for Cmake are:

* `-DBUILD_STATIC_LIBS=[On|Off]` Build static libraries
* `-DBUILD_SHARED_LIBS=[On|Off]` Build shared libraries (if none are set static libraries are built by default)
* `-DCMAKE_BUILD_TYPE=[Release|Debug|RelWithDebInfo|MinSizeRel]` Configure build type and determine optimizations and certain features.
* `-DUSE_CPU_NATIVE=[On|Off]` Native CPU detection is off by default, however it is possible to build a performance-oriented non-fat library tuned to your CPU
* `-DFAT_RUNTIME=[On|Off]` Fat Runtime is only available for X86 32-bit/64-bit and AArch64 architectures on Linux and Windows (MinGW / clang-cl). It is incompatible with `Debug` type and `USE_CPU_NATIVE`.

### Specific options for X86 32-bit/64-bit (Intel/AMD) CPUs

* `-DBUILD_AVX2=[On|Off]` Enable code for AVX2.
* `-DBUILD_AVX512=[On|Off]` Enable code for AVX512. Implies `BUILD_AVX2`.
* `-DBUILD_AVX512VBMI=[On|Off]` Enable code for AVX512 with VBMI extension. Implies `BUILD_AVX512`.

### Specific options for Arm 64-bit CPUs

* `-DBUILD_SVE=[On|Off]` Enable code for SVE, like on AWS Graviton3 CPUs. Not much code is ported just for SVE , but enabling SVE code production, does improve code generation, see [Benchmarks](https://github.com/VectorCamp/vectorscan/wiki/Benchmarks).
* `-DBUILD_SVE2=[On|Off]` Enable code for SVE2, implies `BUILD_SVE`. Most non-Neon code is written for SVE2
* `-DBUILD_SVE2_BITPERM=[On|Off]` Enable code for SVE2_BITPERM harwdare feature, implies `BUILD_SVE2`.
* `-DBUILD_SVE2_LARGE_VECTORS=[On|Off]` Add checks that an SVE2 build only needs on CPUs with vectors longer than 128 bits. Default: Off

## Other options

* `SANITIZE=[address|memory|undefined]` (experimental) Use `libasan` sanitizer to detect possible bugs. For now only `address` is tested. This will eventually be integrated in the CI.
* `BUILD_DOC=[On|Off]` Build Hyperscan/Vectorscan Documentation. Requires Python Sphinx, Python Breathe and Doxygen. Default: OFF

## SIMDe options

* `BUILD_SIMDE_BACKEND=[On|Off]` Enable SIMDe backend. If this is chosen all native (SSE/AVX/AVX512/Neon/SVE/VSX) backends will be disabled and a SIMDe SSE4.2 emulation backend will be enabled. This will enable Vectorscan to build and run on architectures without SIMD.
* `BUILD_SIMDE_NATIVE=[On|Off]` Enable SIMDe native emulation of x86 SSE4.2 intrinsics on the building platform. That is, SSE4.2 intrinsics will be emulated using Neon on an Arm platform, or VSX on a Power platform, etc.
* `NO_SIMDE_IN_FAT=[On|Off]` Do not include SIMDe backend in x86 Fat binary. Using SIMDe backend allows Fat runtimes to run on x86-64-v1 which is SSE2 only.

## Build

If `cmake` has completed successfully you can run `make` in the same directory, if you have a multi-core system with `N` cores, running

```
$ make -j <N>
```

will speed up the process. If all goes well, you should have the vectorscan library compiled.


# Contributions

The official homepage for Vectorscan is at [www.github.com/VectorCamp/vectorscan](https://www.github.com/VectorCamp/vectorscan).

# Vectorscan Development

All development of Vectorscan is done in public. 

# Original Hyperscan links

For reference, the official homepage for Hyperscan is at [www.hyperscan.io](https://www.hyperscan.io).

# Hyperscan Documentation

Information on building the Hyperscan library and using its API is available in
the [Developer Reference Guide](http://intel.github.io/hyperscan/dev-reference/).

And you can find the source code [on Github](https://github.com/intel/hyperscan).

For Intel Hyperscan related issues and questions, please follow the relevant links there.
