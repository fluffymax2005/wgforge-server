cmake_minimum_required(VERSION 3.28)

# This project can also be configured directly, without the daemon's database,
# WireGuard runtime, packaging, or CLI dependencies.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(wgforge-http-tests LANGUAGES C CXX)
    enable_testing()
else()
    enable_language(C)
endif()

find_package(Catch2 3 REQUIRED CONFIG)
find_package(Boost 1.83 REQUIRED COMPONENTS json url CONFIG)
find_package(Threads REQUIRED)
find_package(spdlog REQUIRED CONFIG)
find_library(WGFORGE_TEST_ECONF_LIBRARY NAMES econf REQUIRED)
find_path(WGFORGE_TEST_WGCPP_INCLUDE_DIR NAMES libwgcpp/wginterface.hpp REQUIRED)

get_filename_component(WGFORGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)

add_executable(wgforge_server_test
    wgforge_server_test.cpp
    support/wireguard_key.c
    ../controllers/peer_controller.cpp
    ../controllers/wireguard_interface_controller.cpp
    ../http_server/src/request_handler.cpp
    "${WGFORGE_SOURCE_DIR}/core/src/config_manager.cpp"
)

target_compile_features(wgforge_server_test PRIVATE cxx_std_23)
set_target_properties(wgforge_server_test PROPERTIES
    CXX_EXTENSIONS OFF
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
)
target_include_directories(wgforge_server_test PRIVATE
    "${WGFORGE_SOURCE_DIR}/daemon/entrypoint"
    "${WGFORGE_SOURCE_DIR}/daemon/exceptions"
    "${WGFORGE_SOURCE_DIR}/daemon/http_server/include"
    "${WGFORGE_SOURCE_DIR}/daemon/interfaces"
    "${WGFORGE_SOURCE_DIR}/daemon/controllers"
    "${WGFORGE_SOURCE_DIR}/daemon/dto"
    "${WGFORGE_SOURCE_DIR}/daemon/services"
    "${WGFORGE_SOURCE_DIR}/daemon/classes"
    "${WGFORGE_SOURCE_DIR}/core/include"
    "${WGFORGE_SOURCE_DIR}/core/entities"
    "${WGFORGE_SOURCE_DIR}/contracts/dto"
    "${WGFORGE_TEST_WGCPP_INCLUDE_DIR}"
    "${WGFORGE_TEST_WGCPP_INCLUDE_DIR}/libwgcpp"
)
target_link_libraries(wgforge_server_test PRIVATE
    Catch2::Catch2WithMain
    Boost::headers
    Boost::json
    Boost::url
    Threads::Threads
    spdlog::spdlog
    "${WGFORGE_TEST_ECONF_LIBRARY}"
)

include(Catch)
catch_discover_tests(wgforge_server_test)
