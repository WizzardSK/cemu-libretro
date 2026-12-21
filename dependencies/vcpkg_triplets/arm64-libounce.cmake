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
set(VCPKG_CHAINLOAD_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/libounce-toolchain.cmake")
set(VCPKG_ENV_PASSTHROUGH DEVKITPRO DEVKITA64)

# Everything is linked into the core's shared .nro.
list(APPEND VCPKG_CMAKE_CONFIGURE_OPTIONS "-DCMAKE_POSITION_INDEPENDENT_CODE=ON")
set(VCPKG_C_FLAGS "-fPIC")
set(VCPKG_CXX_FLAGS "-fPIC")
# Headers libounce lacks or has incomplete, for every port and the core
get_filename_component(LIBOUNCE_SHIMS "${CMAKE_CURRENT_LIST_DIR}/../switch2/include" ABSOLUTE)
# dynamic TLS, as for the core (CMakeLists.txt)
set(LIBOUNCE_EXTRA "-isystem ${LIBOUNCE_SHIMS} -ftls-model=global-dynamic -mtls-dialect=trad")

# libounce has no mmap. boost-container's bundled dlmalloc includes
# <sys/mman.h> unless told the system lacks it, and then grows its heap
# through MORECORE (newlib's sbrk) instead.
if(PORT STREQUAL "boost-container")
	string(APPEND LIBOUNCE_EXTRA " -DLACKS_SYS_MMAN_H=1 -DHAVE_MMAP=0")
endif()

# Boost.Config knows no platform for aarch64-none-elf (no __unix__ there),
# so it assumes no pthreads and Boost.Container's mutex falls back to the
# Win32 one. libounce has pthreads and newlib's unistd.h: the generic POSIX
# platform config fits.
if(PORT MATCHES "^boost-")
	string(APPEND LIBOUNCE_EXTRA " -D__unix=1 -DBOOST_HAS_PTHREADS")
endif()

# OpenSSL without what libounce lacks: sockets (no netdb.h), secure memory
# (mmap, mlock), the async jobs (ucontext) and the AF_ALG engine (syslog.h: shim). Cemu uses
# its ciphers and digests, and curl's TLS goes through it.
# no-asm: the assembly needs armcap.c, which finds the CPU's crypto extensions
# by running each instruction under a SIGILL handler (sigsetjmp), and
# libounce has neither the handler nor getauxval to ask instead.
set(CEMU_OPENSSL_EXTRA_OPTIONS no-sock no-dgram no-quic no-secure-memory no-async no-afalgeng no-ui-console no-asm)

# (through libounce-toolchain.cmake: see there)
if(LIBOUNCE_EXTRA)
	list(APPEND VCPKG_CMAKE_CONFIGURE_OPTIONS "-DLIBOUNCE_EXTRA_C_FLAGS=${LIBOUNCE_EXTRA}" "-DLIBOUNCE_EXTRA_CXX_FLAGS=${LIBOUNCE_EXTRA}")
endif()
