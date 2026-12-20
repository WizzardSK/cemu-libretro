# devkitPro's Switch2.cmake, and the flags the arm64-libounce triplet adds
# for a port. vcpkg applies VCPKG_C_FLAGS through its own toolchain files only,
# which a chainloaded one replaces, so the triplet hands its extra flags over
# as LIBOUNCE_EXTRA_C_FLAGS / LIBOUNCE_EXTRA_CXX_FLAGS instead.
include("$ENV{DEVKITPRO}/libounce/cmake/Switch2.cmake")
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES LIBOUNCE_EXTRA_C_FLAGS LIBOUNCE_EXTRA_CXX_FLAGS)
if(LIBOUNCE_EXTRA_C_FLAGS)
	string(APPEND CMAKE_C_FLAGS_INIT " ${LIBOUNCE_EXTRA_C_FLAGS}")
endif()
if(LIBOUNCE_EXTRA_CXX_FLAGS)
	string(APPEND CMAKE_CXX_FLAGS_INIT " ${LIBOUNCE_EXTRA_CXX_FLAGS}")
endif()
