cmake_minimum_required(VERSION 3.28)
project(gzstream
  VERSION 1.5
  DESCRIPTION "Zlib C-library in a C++ iostream"
  HOMEPAGE_URL "https://github.com/kanedo/gzstream")

include(GNUInstallDirs)

find_package(pkgconfig)
pkg_check_modules(ZLIB REQUIRED zlib)

add_library(gzstream SHARED gzstream.C)
set_target_properties(gzstream PROPERTIES SOVERSION ${SOVERSION})
target_include_directories(gzstream PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
  ${ZLIB_INCLUDE_DIRS})
target_link_libraries(gzstream PRIVATE ${ZLIB_LIBRARIES})

add_executable(test_gzip test_gzip.C)
target_link_libraries(test_gzip PRIVATE gzstream)
add_executable(test_gunzip test_gunzip.C)
target_link_libraries(test_gunzip PRIVATE gzstream)

install(TARGETS gzstream
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES gzstream.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/gzstream.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: gzstream
Description: Zlib C-library in a C++ iostream
Version: ${PROJECT_VERSION}
Requires: zlib
Libs: -L\${libdir} -lgzstream
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/gzstream.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
