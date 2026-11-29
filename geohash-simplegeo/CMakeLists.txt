cmake_minimum_required(VERSION 3.28)
project(geohash-simplegeo
  VERSION 0.0.0
  DESCRIPTION "Pure C implementation of the Geohash algorithm"
  HOMEPAGE_URL "https://github.com/simplegeo/libgeohash")

include(GNUInstallDirs)
include(CTest)

add_library(geohash-simplegeo SHARED geohash.c)
set_target_properties(geohash-simplegeo PROPERTIES SOVERSION 0)

install(TARGETS geohash-simplegeo
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

add_executable(geohash-simplegeo-test geohash_test.c)
target_link_libraries(geohash-simplegeo-test geohash-simplegeo)
add_test(NAME geohash-simplegeo-test COMMAND geohash-simplegeo-test)

install(FILES geohash.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} RENAME geohash-simplegeo.h)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/geohash-simplegeo.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: geohash-simplegeo
Description: Pure C implementation of the Geohash algorithm
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lgeohash-simplegeo
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/geohash-simplegeo.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
