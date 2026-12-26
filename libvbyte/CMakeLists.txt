cmake_minimum_required(VERSION 3.16)
project(libvbyte VERSION 0 LANGUAGES C CXX)

include(GNUInstallDirs)

add_library(vbyte SHARED
    vbyte.cc
    varintdecode.c
)
set_target_properties(vbyte PROPERTIES SOVERSION 0)
target_compile_options(vbyte PRIVATE $<$<COMPILE_LANGUAGE:C>:-mavx>)
target_include_directories(vbyte PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>)

install(TARGETS vbyte
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES vbyte.h varintdecode.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/libvbyte
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libvbyte.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libvbyte
Description: Fast implementation for varbyte 32bit/64bit integer compression
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lvbyte
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libvbyte.pc"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

enable_testing()
find_package(Boost REQUIRED COMPONENTS chrono system)
add_executable(test_vbyte test.cc)
target_compile_options(test_vbyte PRIVATE -UNDEBUG)
target_link_libraries(test_vbyte PRIVATE vbyte Boost::chrono Boost::system)
add_test(NAME test_vbyte COMMAND test_vbyte)
