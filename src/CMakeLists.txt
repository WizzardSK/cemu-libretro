project(cemuMain)

option(CEMU_CXX_FLAGS "Additional flags used for compiling Cemu source code")
separate_arguments(CEMU_CXX_FLAGS NATIVE_COMMAND ${CEMU_CXX_FLAGS})
if(CEMU_CXX_FLAGS)
	add_compile_options(${CEMU_CXX_FLAGS})
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
	message( FATAL_ERROR "Pointers are not 64bit" )
endif()

if(MSVC)
	add_compile_definitions(WIN32_LEAN_AND_MEAN CURL_STATICLIB)
	# generate symbols for Release build
	string(APPEND CMAKE_CXX_FLAGS_RELEASE " /Zi")
elseif(UNIX)
	if(APPLE)
		if (ENABLE_VULKAN)
			add_compile_definitions(
				_XOPEN_SOURCE
				VK_USE_PLATFORM_MACOS_MVK
				VK_USE_PLATFORM_METAL_EXT
			)
		else()
			add_compile_definitions(_XOPEN_SOURCE)
		endif()
	elseif(ANDROID)
		# there is no X11 or Wayland here, and the Vulkan headers would go
		# looking for xcb/xcb.h if the desktop surfaces stayed on
		add_compile_definitions(VK_USE_PLATFORM_ANDROID_KHR)
	elseif(WEBOS)
		# Same gap as Android, without an Android surface to put in its place:
		# the frontend owns the window here, so the core creates no surface at
		# all and no platform surface extension is defined.
	else()
		if (ENABLE_VULKAN)
			add_compile_definitions(
				VK_USE_PLATFORM_XLIB_KHR # legacy. Do we need to support XLIB surfaces?
				VK_USE_PLATFORM_XCB_KHR
			)
			if (ENABLE_WAYLAND)
				add_compile_definitions(VK_USE_PLATFORM_WAYLAND_KHR)
			endif()
		endif()
	endif()
	# warnings
	if(CMAKE_C_COMPILER_ID STREQUAL "Clang")
		add_compile_options(-Wno-ambiguous-reversed-operator)
	endif()

    add_compile_options(-Wno-multichar -Wno-invalid-offsetof -Wno-switch -Wno-ignored-attributes -Wno-deprecated-enum-enum-conversion)
endif()

set(CMAKE_INCLUDE_CURRENT_DIR ON)

# on msvc we can reuse the PCH from CemuCommon, on other platforms it's not straight forward to reuse the PCH so we opt out of it
function(cemu_use_precompiled_header target_name)
	if(MSVC)
		target_precompile_headers(${target_name} REUSE_FROM CemuCommon)
	else()
		target_precompile_headers(${target_name} PRIVATE "${CMAKE_SOURCE_DIR}/src/Common/precompiled.h")
	endif()
endfunction()

add_subdirectory(Common)
add_subdirectory(gui)
add_subdirectory(Cafe)
add_subdirectory(Cemu)
add_subdirectory(config)
add_subdirectory(input)
add_subdirectory(audio)
add_subdirectory(util)
add_subdirectory(imgui)
add_subdirectory(resource)

if(ENABLE_LIBRETRO)
	# ========================================
	# Libretro core shared library
	# ========================================
	include(${CMAKE_CURRENT_SOURCE_DIR}/libretro/embed_graphic_packs.cmake)
	libretro_embed_graphic_packs(${CMAKE_CURRENT_BINARY_DIR}/libretro_graphic_packs.cpp)

	add_library(cemu_libretro SHARED
		main.cpp
		mainLLE.cpp
		libretro/CemuLibretro.cpp
		libretro/LibretroAudioAPI.cpp
		libretro/LibretroWindowSystem.cpp
		libretro/LibretroGraphicPacks.cpp
		${CMAKE_CURRENT_BINARY_DIR}/libretro_graphic_packs.cpp
	)

	target_include_directories(cemu_libretro PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}
		${CMAKE_CURRENT_SOURCE_DIR}/gui
		${CMAKE_CURRENT_SOURCE_DIR}/libretro
	)

	# upstream moved the common declarations (uint32, std::span, the _mm_pause
	# shim) behind precompiled.h and force-includes it per target; without this
	# the core's own translation units no longer see them
	# not cemu_use_precompiled_header(): on MSVC that reuses CemuCommon's PCH, and
	# since this target links CemuCommon too the pch object lands in the link
	# twice (C4727, then LNK1257 in code generation). Give it its own.
	target_precompile_headers(cemu_libretro PRIVATE "${CMAKE_SOURCE_DIR}/src/Common/precompiled.h")

	if(ENABLE_VULKAN)
		target_compile_definitions(cemu_libretro PRIVATE ENABLE_VULKAN)
		# The frontend's Vulkan queue wrapper, and libretro_vulkan.h with it -
		# that header includes vulkan/vulkan.h, which a build without Vulkan has
		# no reason to have installed (and an iOS or tvOS one does not).
		target_sources(cemu_libretro PRIVATE
			libretro/LibretroVkQueue.cpp
			libretro/LibretroVkQueue.h
		)
	endif()

	set_property(TARGET cemu_libretro PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

	set_target_properties(cemu_libretro PROPERTIES
		RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../bin/$<1:>"
		LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../bin/$<1:>"
		OUTPUT_NAME "cemu_libretro"
		PREFIX ""
	)

	# Where a frontend that builds its cores, such as Kodi's game add-ons,
	# looks for them
	install(TARGETS cemu_libretro
		LIBRARY DESTINATION lib/libretro
		RUNTIME DESTINATION lib/libretro
	)

	target_link_libraries(cemu_libretro PRIVATE
		libzip::zip
		CemuAudio
		CemuCafe
		CemuCommon
		CemuComponents
		CemuConfig
		CemuGui
		CemuInput
		CemuUtil
		CemuResource
		ZArchive::zarchive
	)

	# glslang built without its 'opt' feature does not reference SPIRV-Tools at
	# all (its own config guards find_dependency behind if(OFF)), and the vcpkg
	# port then never installs those libraries. Only link them when present.
	find_library(SPIRV_TOOLS_LIBRARY NAMES SPIRV-Tools)
	find_library(SPIRV_TOOLS_OPT_LIBRARY NAMES SPIRV-Tools-opt)
	if(SPIRV_TOOLS_LIBRARY AND SPIRV_TOOLS_OPT_LIBRARY)
		target_link_libraries(cemu_libretro PRIVATE
			${SPIRV_TOOLS_LIBRARY} ${SPIRV_TOOLS_OPT_LIBRARY})
	endif()

	if(WIN32)
		# ws2_32: util/Socket's WSAPoll and WSAIoctl; its #pragma comment(lib)
		# is MSVC's, the MinGW build would not link it
		target_link_libraries(cemu_libretro PRIVATE opengl32 ws2_32)
		# imgui pulls fontawesome out of the resource archive, so none of it may
		# be dropped. link.exe and the MinGW ld spell that differently.
		if(MSVC)
			target_link_options(cemu_libretro PRIVATE "/WHOLEARCHIVE:$<TARGET_FILE:CemuResource>")
		else()
			target_link_options(cemu_libretro PRIVATE "LINKER:--whole-archive" $<TARGET_FILE:CemuResource> "LINKER:--no-whole-archive")
		endif()
		# No version script needed - the retro_* entry points carry RETRO_API,
		# which is __declspec(dllexport) when building a core on Windows.
	endif()

	if(SWITCH2)
		# Switch 2 (libounce): RetroArch loads a core .nro by its DT_SONAME,
		# which has to be the file's name; the .nro is made from this ELF
		# (elf2nro). Only retro_* exported, as on Linux.
		set_target_properties(cemu_libretro PROPERTIES
			OUTPUT_NAME "cemu_libretro_libounce"
			SUFFIX ".elf"
			NO_SONAME ON)
		target_sources(cemu_libretro PRIVATE "${CMAKE_SOURCE_DIR}/src/switch2/switch2_posix.cpp" "${CMAKE_SOURCE_DIR}/src/switch2/switch2_steps.cpp" "${CMAKE_SOURCE_DIR}/src/switch2/switch2_thread.cpp" "${CMAKE_SOURCE_DIR}/src/switch2/Switch2Jit.cpp")
		target_link_options(cemu_libretro PRIVATE
			"-Wl,-soname,cemu_libretro_libounce.nro"
			"-Wl,-Bsymbolic"
			"-Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/libretro/link.T"
			"LINKER:--whole-archive" $<TARGET_FILE:CemuResource> "LINKER:--no-whole-archive")
	endif()

	if(UNIX AND NOT APPLE)
		if(ANDROID)
			# No desktop GL and no X11 here - GLES/EGL plus the NDK libraries.
			target_link_libraries(cemu_libretro PRIVATE EGL GLESv3 log android)
		elseif(WEBOS)
			# Nothing: no X11 and no desktop GL, and the core does not take GLES
			# either - ENABLE_OPENGL is off here, and the EGL/GLX code in
			# CemuLibretro.cpp is all behind it. Vulkan is loaded at run time.
		else()
			# EGL alone. No libGL and no libX11: GL's functions are loaded
			# by the renderer, GLX's and Xlib's are found at run time
			# (CemuLibretro.cpp), so the core loads without X11.
			target_link_libraries(cemu_libretro PRIVATE EGL)
		endif()
		# Force all CemuResource symbols (imgui needs fontawesome from resource archive)
		target_link_options(cemu_libretro PRIVATE "LINKER:--whole-archive" $<TARGET_FILE:CemuResource> "LINKER:--no-whole-archive")
		target_link_options(cemu_libretro PRIVATE -z noexecstack)
		target_link_options(cemu_libretro PRIVATE "$<$<CONFIG:Release>:-Xlinker;--strip-debug>")
		# Only export retro_* symbols
		target_link_options(cemu_libretro PRIVATE "-Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/libretro/link.T")
	endif()

	if (BSD)
		target_link_libraries(cemu_libretro PRIVATE execinfo SPIRV-Tools SPIRV-Tools-opt)
	endif()

endif()
