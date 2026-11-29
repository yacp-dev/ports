cmake_minimum_required(VERSION 3.28)
project(geohash-skeeto
  VERSION 0.0.0
  DESCRIPTION "Fast, lean, efficient geohash C library"
  HOMEPAGE_URL "https://github.com/skeeto/geohash")

include(GNUInstallDirs)
include(CTest)

add_library(geohash-skeeto SHARED geohash.c)
set_target_properties(geohash-skeeto PROPERTIES SOVERSION 0)

install(TARGETS geohash-skeeto
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

add_executable(geohash etc/example.c)
target_link_libraries(geohash geohash-skeeto)
set_target_properties(geohash PROPERTIES OUTPUT_NAME geohash-skeeto)
install(TARGETS geohash RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

add_executable(geohash-test tests/tests.c)
target_link_libraries(geohash-test geohash-skeeto)
add_test(NAME geohash-test COMMAND geohash-test)
add_executable(geohash-benchmark tests/benchmark.c)
target_link_libraries(geohash-benchmark geohash-skeeto)
add_test(NAME geohash-benchmark COMMAND geohash-benchmark)

install(FILES geohash.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} RENAME geohash-skeeto.h)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/geohash-skeeto.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: geohash-skeeto
Description: Fast, lean, efficient geohash C library
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lgeohash-skeeto
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/geohash-skeeto.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
