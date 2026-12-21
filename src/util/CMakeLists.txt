add_library(CemuUtil
  bootSound/BootSoundReader.cpp
  bootSound/BootSoundReader.h
  ChunkedHeap/ChunkedHeap.h
  containers/flat_hash_map.hpp
  containers/IntervalBucketContainer.h
  containers/LookupTableL3.h
  containers/RangeStore.h
  containers/robin_hood.h
  containers/SmallBitset.h
  crypto/aes128.cpp
  crypto/aes128.h
  crypto/crc32.cpp
  crypto/crc32.h
  crypto/md5.cpp
  crypto/md5.h
  DXGIWrapper/DXGIWrapper.h
  EventService.h
  Fiber/Fiber.h
  helpers/ClassWrapper.h
  helpers/ConcurrentQueue.h
  helpers/enum_array.hpp
  helpers/fixedSizeList.h
  helpers/fspinlock.h
  helpers/helpers.cpp
  helpers/helpers.h
  helpers/MapAdaptor.h
  helpers/MemoryPool.h
  helpers/ringbuffer.h
  helpers/StateHasher.h
  helpers/Semaphore.h
  helpers/Serializer.cpp
  helpers/Serializer.h
  helpers/Singleton.h
  helpers/StringBuf.h
  helpers/StringHelpers.h
  helpers/StringParser.h
  helpers/SystemException.h
  helpers/TempState.h
  helpers/ZipArchive.h
  highresolutiontimer/HighResolutionTimer.cpp
  highresolutiontimer/HighResolutionTimer.h
  ImageWriter/bmp.h
  ImageWriter/tga.h
  IniParser/IniParser.cpp
  IniParser/IniParser.h
  math/glm.h
  math/quaternion.h
  math/vector2.h
  math/vector3.h
  MemMapper/MemMapper.h
  Socket/Socket.cpp
  Socket/Socket.h
  SystemInfo/SystemInfo.cpp
  SystemInfo/SystemInfo.h
  ThreadPool/ThreadPool.h
  tinyxml2/tinyxml2.cpp
  tinyxml2/tinyxml2.h
  VirtualHeap/VirtualHeap.cpp
  VirtualHeap/VirtualHeap.h
  Zir/Core/IR.cpp
  Zir/Core/IR.h
  Zir/Core/ZirUtility.h
  Zir/Core/ZpIRBuilder.h
  Zir/Core/ZpIRDebug.h
  Zir/Core/ZpIRPasses.h
  Zir/Core/ZpIRScheduler.h
  Zir/EmitterGLSL/ZpIREmitGLSL.cpp
  Zir/EmitterGLSL/ZpIREmitGLSL.h
  Zir/Passes/RegisterAllocatorForGLSL.cpp
  Zir/Passes/ZpIRRegisterAllocator.cpp
)

if(WIN32)
	target_sources(CemuUtil PRIVATE Fiber/FiberWin.cpp)
	target_sources(CemuUtil PRIVATE MemMapper/MemMapperWin.cpp)
	target_sources(CemuUtil PRIVATE SystemInfo/SystemInfoWin.cpp)
	if(NOT MSVC)
		# SystemInfoWin.cpp asks for ntdll with #pragma comment(lib), which only
		# MSVC honours, and it takes GetProcessMemoryInfo() from psapi.
		target_link_libraries(CemuUtil PRIVATE ntdll psapi)
	endif()
elseif(SWITCH2)
	# no ucontext in newlib either: the Android fibers (Boost.Context), with
	# their stacks from the heap (src/switch2/include/sys/mman.h)
	target_sources(CemuUtil PRIVATE Fiber/FiberAndroid.cpp)
	target_sources(CemuUtil PRIVATE MemMapper/MemMapperSwitch2.cpp)
	# no /proc nor process times to read on Horizon
	target_sources(CemuUtil PRIVATE SystemInfo/SystemInfoStub.cpp)
	target_link_libraries(CemuUtil PRIVATE Boost::context)
elseif(ANDROID)
	# no ucontext in bionic, so Android switches stacks with Boost.Context
	target_sources(CemuUtil PRIVATE Fiber/FiberAndroid.cpp)
	target_sources(CemuUtil PRIVATE MemMapper/MemMapperUnix.cpp)
	target_sources(CemuUtil PRIVATE SystemInfo/SystemInfoUnix.cpp)
	target_sources(CemuUtil PRIVATE SystemInfo/SystemInfoLinux.cpp)
	target_link_libraries(CemuUtil PRIVATE Boost::context)
elseif(UNIX)
	target_sources(CemuUtil PRIVATE Fiber/FiberUnix.cpp)
	target_sources(CemuUtil PRIVATE MemMapper/MemMapperUnix.cpp)
	target_sources(CemuUtil PRIVATE SystemInfo/SystemInfoUnix.cpp)
	if(NOT APPLE)
		target_sources(CemuUtil PRIVATE SystemInfo/SystemInfoLinux.cpp)
	else()
		target_sources(CemuUtil PRIVATE SystemInfo/SystemInfoMac.cpp)
	endif()
else()
	target_sources(CemuUtil PRIVATE SystemInfo/SystemInfoStub.cpp)
endif()

set_property(TARGET CemuUtil PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

cemu_use_precompiled_header(CemuUtil)

if (ENABLE_LIBUSB)
  target_sources(CemuUtil PRIVATE
    libusbWrapper/libusbWrapper.cpp
    libusbWrapper/libusbWrapper.h
  )
endif()

target_include_directories(CemuUtil PUBLIC "../")

target_link_libraries(CemuUtil PRIVATE
  CemuCommon
)
