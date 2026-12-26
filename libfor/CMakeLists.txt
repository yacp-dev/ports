cmake_minimum_required(VERSION 3.28)
project(libfor
  VERSION 0
  DESCRIPTION "Very fast scalar implementation for Frame Of Reference integer compression"
  HOMEPAGE_URL "https://github.com/cruppstahl/libfor"
  LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

add_library(for SHARED for.c)
set_target_properties(for PROPERTIES SOVERSION 0)

install(TARGETS for
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES for.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/libfor)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libfor.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libfor
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lfor
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libfor.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

if(BUILD_TESTING)
  add_executable(test_for test.c)
  set_target_properties(test_for PROPERTIES OUTPUT_NAME test)
  target_link_libraries(test_for PRIVATE for)
  add_test(NAME test COMMAND test_for)

  add_executable(benchmark benchmark.c)
  target_link_libraries(benchmark PRIVATE for)
  add_test(NAME benchmark COMMAND benchmark)
endif()
