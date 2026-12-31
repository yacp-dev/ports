cmake_minimum_required(VERSION 3.28)
project(nxjson
  VERSION 0
  DESCRIPTION "Very small JSON parser written in C"
  HOMEPAGE_URL "https://github.com/thestr4ng3r/nxjson")

include(GNUInstallDirs)
include(CTest)

add_library(nxjson SHARED nxjson.c)
set_target_properties(nxjson PROPERTIES SOVERSION 0)
install(TARGETS nxjson
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

add_executable(nxjson_test test.c)
target_link_libraries(nxjson_test nxjson)

install(FILES nxjson.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/nxjson.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: nxjson
Description: Very small JSON parser written in C
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lnxjson
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/nxjson.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
