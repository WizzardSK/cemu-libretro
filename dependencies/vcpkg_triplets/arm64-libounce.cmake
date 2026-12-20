# Nintendo Switch 2 homebrew (libounce), for the libretro core's Switch 2 job.
#
# As arm64-webos: vcpkg builds each port with the toolchain its triplet names,
# not with the one the top-level CMakeLists chainloads, so devkitPro's
# Switch2.cmake is handed over here. The ports are told the system is Linux,
# which is what their build scripts know how to drive for an aarch64 Unix with
# a GCC; the toolchain file then supplies the real compiler, sysroot and flags
# (newlib + libounce, NINTENDO_SWITCH/NINTENDO_SWITCH2).
set(VCPKG_TARGET_ARCHITECTURE arm64)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_LIBRARY_LINKAGE static)
set(VCPKG_CMAKE_SYSTEM_NAME Linux)

if(NOT DEFINED ENV{DEVKITPRO})
	message(FATAL_ERROR "arm64-libounce: DEVKITPRO is not set - source $DEVKITPRO/switch2vars.sh in the libounce image")
endif()
set(VCPKG_CHAINLOAD_TOOLCHAIN_FILE "$ENV{DEVKITPRO}/libounce/cmake/Switch2.cmake")
set(VCPKG_ENV_PASSTHROUGH DEVKITPRO DEVKITA64)

# Everything is linked into the core's shared .nro.
list(APPEND VCPKG_CMAKE_CONFIGURE_OPTIONS "-DCMAKE_POSITION_INDEPENDENT_CODE=ON")
set(VCPKG_C_FLAGS "-fPIC")
set(VCPKG_CXX_FLAGS "-fPIC")

# libounce has no mmap. boost-container's bundled dlmalloc includes
# <sys/mman.h> unless told the system lacks it, and then grows its heap
# through MORECORE (newlib's sbrk) instead.
if(PORT STREQUAL "boost-container")
	string(APPEND VCPKG_C_FLAGS " -DLACKS_SYS_MMAN_H=1 -DHAVE_MMAP=0")
	string(APPEND VCPKG_CXX_FLAGS " -DLACKS_SYS_MMAN_H=1 -DHAVE_MMAP=0")
endif()
