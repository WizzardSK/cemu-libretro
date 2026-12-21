#include <cstdint>
#include <ctime>

uint32_t GetTickCount()
{
#if BOOST_OS_LINUX
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC_RAW, &ts);
	return (1000 * ts.tv_sec + ts.tv_nsec / 1000000);
#elif BOOST_OS_MACOS || BOOST_OS_IOS
	// iOS and tvOS too, or this returned no value there at all.
	return clock_gettime_nsec_np(CLOCK_MONOTONIC_RAW) / 1000000;
#else
	// BSD, and Horizon (Switch 2), which Boost.Predef does not know: without
	// this branch the function returned nothing there and ran off its end
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (1000 * ts.tv_sec + ts.tv_nsec / 1000000);
#endif

}
