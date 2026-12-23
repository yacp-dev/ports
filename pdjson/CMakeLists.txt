cmake_minimum_required(VERSION 3.10)
project(pdjson VERSION 0 LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

add_library(pdjson SHARED pdjson.c)
set_target_properties(pdjson PROPERTIES SOVERSION 0)

install(TARGETS pdjson
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES pdjson.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

if(BUILD_TESTING)
  add_executable(pdjson-pretty tests/pretty.c)
  target_link_libraries(pdjson-pretty pdjson)
  add_executable(pdjson-stream tests/stream.c)
  target_link_libraries(pdjson-stream pdjson)
  add_executable(pdjson-tests tests/tests.c)
  target_link_libraries(pdjson-tests pdjson)
  add_test(NAME pdjson-tests COMMAND pdjson-tests)
endif()

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/pdjson.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: pdjson
Description: Public Domain JSON Parser for C
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lpdjson
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/pdjson.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
