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

include(GNUInstallDirs)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(TARGETS bserial EXPORT bserialTargets)

install(EXPORT bserialTargets
    NAMESPACE bserial::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/bserial
)
