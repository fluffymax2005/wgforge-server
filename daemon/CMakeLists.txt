#
# CMakeLists.txt
# wgforge-server — Backend to manage Wireguard
# Copyright (C) 2026  Ledovskiy Maksim aka fluffymax2005
# <santech_montage@mail.ru>
#
# This file is part of wgforge.
#
# wgforge-server is free software: you can redistribute it and/or
# modify it under the terms of the GNU Lesser General Public
# License as published by the Free Software Foundation,
# either version 3 of the License, or (at your option) any later version.
#
# wgforge-server is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
# Lesser General Public License for more details.
#
# You should have received a copy of the GNU Lesser General Public
# License along with wgforge-server. If not, see <https://www.gnu.org/licenses/>.
#

set(WGFORGE_SERVER_NAME wgforge-server)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(${WGFORGE_SERVER_NAME} VERSION 1.0.0 LANGUAGES CXX)

if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

# Configure just the isolated HTTP/controller tests, without runtime services.
option(WGFORGE_HTTP_TESTS_ONLY "Build only the isolated daemon HTTP tests" OFF)
if(WGFORGE_HTTP_TESTS_ONLY)
    enable_testing()
    add_subdirectory(tests)
    return()
endif()

# Deps
find_package(PkgConfig REQUIRED)
pkg_check_modules(${WGFORGE_SERVER_NAME}_DEPS REQUIRED IMPORTED_TARGET
    fmt
    spdlog
    libcurl
    libnl-3.0
    libnl-route-3.0
    libeconf
    catch2
)

# Custom self written library
find_package(wgcpp REQUIRED)

# Boost
find_package(Boost 1.83 REQUIRED COMPONENTS json url describe CONFIG)

include(GNUInstallDirs)

add_executable(${WGFORGE_SERVER_NAME}
    entrypoint/main.cpp
    entrypoint/initializer.cpp

    http_server/src/connection.cpp
    http_server/src/connection_manager.cpp
    http_server/src/request_handler.cpp
    http_server/src/wgforgeserver.cpp

    classes/spdlogger.cpp
    classes/configuration_root.cpp
    classes/configuration_section.cpp

    controllers/peer_controller.cpp
    controllers/wireguard_interface_controller.cpp

    services/peer_service.cpp
    services/wireguard_interface_service.cpp
    services/peer_expiry_scheduler.cpp
    services/json_localizer.cpp
)


target_include_directories(${WGFORGE_SERVER_NAME}
    PRIVATE
        entrypoint/
        exceptions/
        http_server/include/
        interfaces/
        repositories/
        classes/
        controllers/
        dto/
        services/
)

# Locales
target_compile_definitions(${WGFORGE_SERVER_NAME}
    PRIVATE
        LOCALES_DIR="${CMAKE_INSTALL_FULL_DATADIR}/${PROJECT_NAME}/locales"
)
install(DIRECTORY locales/
    DESTINATION ${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}/locales
)

# Add Boost.DI (boost-ext library)
if (NOT TARGET Boost.DI)
    add_subdirectory(${LIBS_DIR}/Boost.DI ${CMAKE_CURRENT_BINARY_DIR}/Boost.DI)
endif()

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        PkgConfig::${WGFORGE_SERVER_NAME}_DEPS

        Boost::url
        Boost::json
        Boost::describe
        Boost.DI

        wgcpp

        wgforge-core
        wgforge-contracts
)

target_compile_definitions(${WGFORGE_SERVER_NAME}
    PRIVATE
        WGFORGE_SERVER_STRING="${WGFORGE_SERVER_NAME}"
)

install(TARGETS ${WGFORGE_SERVER_NAME}
    RUNTIME DESTINATION bin
    COMPONENT wgforge-server
)
