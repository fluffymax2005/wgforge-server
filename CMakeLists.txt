cmake_minimum_required(VERSION 3.28)

set(PROJECT_NAME_CORE wgforge)

project(${PROJECT_NAME_CORE} VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(LIBS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libs)

# Setup ENV vars for libs package manager
if (NOT DEFINED ENV{VCPKG_ROOT})
    message(FATAL_ERROR "Environment variable \"VCPKG_ROOT\" not defined. Possible solution: clone vcpkg from official GitHub repository, install it then assign \"VCPKG_ROOT\" to clone repo directory")
endif()

set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE FILEPATH "vcpkg toolchain")

option(DOCKER_BUILD "Building inside Docker" OFF)
option(WGFORGE_HTTP_TESTS_ONLY "Build only the isolated daemon HTTP tests" OFF)
if(WGFORGE_HTTP_TESTS_ONLY)
    enable_testing()
    add_subdirectory(daemon)
    return()
endif()

add_subdirectory(core)
add_subdirectory(contracts)

# Exclude generating for wgforge-cli
if (NOT DOCKER_BUILD)
    add_subdirectory(cli)
endif()

if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    add_subdirectory(daemon)
endif()

# Debian and Ubuntu
set(CPACK_PACKAGE_NAME "wgforge")
set(CPACK_PACKAGE_VENDOR "Ledovskiy Maksim")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_GENERATOR "DEB;RPM;TGZ")

# Debian and Ubuntu
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Ledovskiy Maksim <santech_montage@mail.ru>")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libnl-3-200, libnl-route-3-200, libcurl4")

# Post install scripts
set(CPACK_DEBIAN_PACKAGE_POSTINST_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/packaging/postinst")
set(CPACK_RPM_POST_INSTALL_SCRIPT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/packaging/post_rpm.sh")

include(CPack)


