cmake_minimum_required(VERSION 3.28)
project(ltsv4c
  VERSION 0
  DESCRIPTION "Ltsv parser in C89"
  HOMEPAGE_URL "https://github.com/9re/ltsv4c"
  LANGUAGES C)

include(GNUInstallDirs)

add_library(ltsv4c SHARED ltsv4c.c)
set_target_properties(ltsv4c PROPERTIES SOVERSION 0)
install(TARGETS ltsv4c
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES ltsv4c.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

add_executable(ltsv4c_test test.c)
set_target_properties(ltsv4c_test PROPERTIES OUTPUT_NAME test)
target_link_libraries(ltsv4c_test ltsv4c)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/ltsv4c.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: ltsv4c
Description: Ltsv parser in C89
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lltsv4c
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/ltsv4c.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
