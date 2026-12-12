cmake_minimum_required(VERSION 3.28)
project(microtar
  VERSION 0.1.0
  DESCRIPTION "Lightweight tar library written in ANSI C"
  HOMEPAGE_URL "https://github.com/rxi/microtar")

include(GNUInstallDirs)
include(CTest)

file(GLOB_RECURSE LIB_SOURCES "src/*.c")
add_library(microtar SHARED "${LIB_SOURCES}")
set_target_properties(microtar PROPERTIES SOVERSION 0)

install(TARGETS microtar
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES src/microtar.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/microtar.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: microtar
Description: Lightweight tar library written in ANSI C
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lmicrotar
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/microtar.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
