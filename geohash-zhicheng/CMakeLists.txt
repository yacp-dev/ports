cmake_minimum_required(VERSION 3.28)
project(geohash-zhicheng
  VERSION 0.0.0
  DESCRIPTION "Geohash C implementation"
  HOMEPAGE_URL "https://github.com/zhicheng/geohash")

include(GNUInstallDirs)
include(CTest)

add_library(geohash-zhicheng SHARED geohash.c)
set_target_properties(geohash-zhicheng PROPERTIES SOVERSION 0)

install(TARGETS geohash-zhicheng
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

add_executable(geohash main.c)
target_link_libraries(geohash geohash-zhicheng)
set_target_properties(geohash PROPERTIES OUTPUT_NAME geohash-zhicheng)
install(TARGETS geohash RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(FILES geohash.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} RENAME geohash-zhicheng.h)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/geohash-zhicheng.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: geohash-zhicheng
Description: Geohash C implementation
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lgeohash-zhicheng
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/geohash-zhicheng.pc" DESTINATION "${CMAKE_INSTALL_LIBDIR}/pkgconfig")
