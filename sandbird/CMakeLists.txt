cmake_minimum_required(VERSION 3.28)
project(sandbird LANGUAGES C)

include(GNUInstallDirs)

add_library(sandbird SHARED src/sandbird.c)
set_target_properties(sandbird PROPERTIES SOVERSION 0)

install(TARGETS sandbird
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES src/sandbird.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/sandbird.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: sandbird
Description: Tiny embeddable HTTP server
Version: ${VERSION}
Libs: -L\${libdir} -lsandbird
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/sandbird.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
