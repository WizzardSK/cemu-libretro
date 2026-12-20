cmake_minimum_required(VERSION 3.16)
project(curl_stub C)

add_library(libcurl STATIC curl_stub.c)
set_target_properties(libcurl PROPERTIES OUTPUT_NAME curl EXPORT_NAME libcurl)
target_include_directories(libcurl PUBLIC
    $<BUILD_INTERFACE:${CURL_SOURCE}/include>
    $<INSTALL_INTERFACE:include>)
target_compile_definitions(libcurl PUBLIC CURL_STATICLIB)

install(TARGETS libcurl EXPORT CURLTargets ARCHIVE DESTINATION lib)
install(DIRECTORY "${CURL_SOURCE}/include/curl" DESTINATION include FILES_MATCHING PATTERN "*.h")
install(EXPORT CURLTargets NAMESPACE CURL:: DESTINATION lib/cmake/CURL)
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/CURLConfig.cmake"
    "include(\"\${CMAKE_CURRENT_LIST_DIR}/CURLTargets.cmake\")\nset(CURL_FOUND TRUE)\nset(CURL_VERSION_STRING 8.11.1)\nset(CURL_LIBRARIES CURL::libcurl)\nset(CURL_INCLUDE_DIRS \"\${CMAKE_CURRENT_LIST_DIR}/../../include\")\n")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/CURLConfigVersion.cmake"
    "set(PACKAGE_VERSION 8.11.1)\nset(PACKAGE_VERSION_COMPATIBLE TRUE)\nif(PACKAGE_FIND_VERSION VERSION_EQUAL PACKAGE_VERSION)\n  set(PACKAGE_VERSION_EXACT TRUE)\nendif()\n")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/CURLConfig.cmake" "${CMAKE_CURRENT_BINARY_DIR}/CURLConfigVersion.cmake" DESTINATION lib/cmake/CURL)
