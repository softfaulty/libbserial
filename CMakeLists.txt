cmake_minimum_required(VERSION 3.21)

project(bserial
    VERSION 0.1.0
    DESCRIPTION "A lightweight C++ binary serialization library"
    LANGUAGES CXX
)

add_library(bserial INTERFACE)
add_library(bserial::bserial ALIAS bserial)

target_compile_features(bserial INTERFACE cxx_std_20)

target_include_directories(bserial
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

option(BSERIAL_BUILD_EXAMPLES "Build the example programs" OFF)

if(BSERIAL_BUILD_EXAMPLES)
    foreach(name IN ITEMS basic containers custom_types)
        add_executable(bserial_${name} examples/${name}.cpp)
        target_link_libraries(bserial_${name} PRIVATE bserial::bserial)
    endforeach()
endif()

include(GNUInstallDirs)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(TARGETS bserial EXPORT bserialTargets)

install(EXPORT bserialTargets
    NAMESPACE bserial::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/bserial
)

include(CMakePackageConfigHelpers)

configure_package_config_file(cmake/bserialConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/bserialConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/bserial
)

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/bserialConfigVersion.cmake
    COMPATIBILITY SameMinorVersion
    ARCH_INDEPENDENT
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/bserialConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/bserialConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/bserial
)
