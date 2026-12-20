# Switch 2 (libounce) has no sockets (no netinet/in.h, no -lsocket), so curl
# cannot be built. Cemu calls libcurl for its online features only (account
# and title services, BOSS, Miiverse, the games' own nlibcurl): this port
# installs curl's real headers and a libcurl whose every transfer fails with
# CURLE_COULDNT_CONNECT, which those callers already handle as "offline".
vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO curl/curl
    REF curl-8_11_1
    SHA512 ab54562a70209da20fa3d797029dc7022a37b7c501e50250503721251cbf209938fb37ffc1dc9d82c451b1da1b76c79f35c53953b029b5b000903db98aee5840
)

vcpkg_cmake_configure(
    SOURCE_PATH "${CMAKE_CURRENT_LIST_DIR}/stub"
    OPTIONS "-DCURL_SOURCE=${SOURCE_PATH}"
)
vcpkg_cmake_install()
vcpkg_cmake_config_fixup(PACKAGE_NAME CURL CONFIG_PATH lib/cmake/CURL)

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include")
vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/COPYING")
