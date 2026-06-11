cmake_minimum_required(VERSION 3.14)
project(libA VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_library(libA SHARED
    src/liba.cpp
)

target_include_directories(libA
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_definitions(libA
    PRIVATE
        "TARGET_IP_ADDRESS=\"placeholder\""
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(TARGETS libA
    EXPORT libATargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT libATargets
    FILE libATargets.cmake
    NAMESPACE libA::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libA
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/libAConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/libAConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libA
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/libAConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/libAConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/libAConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libA
)
