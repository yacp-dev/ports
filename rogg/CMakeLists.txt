cmake_minimum_required(VERSION 3.28)
project(rogg
  VERSION 0.4
  DESCRIPTION "Small library for manipulating Ogg streams in memory"
  HOMEPAGE_URL "https://gitlab.xiph.org/xiph/rogg")

include(GNUInstallDirs)

add_library(rogg SHARED rogg.c)
set_target_properties(rogg PROPERTIES SOVERSION 0)
install(TARGETS rogg
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

file(GLOB_RECURSE BIN_SOURCES "rogg_*.c")
foreach(BIN_SOURCE ${BIN_SOURCES})
  cmake_path(GET BIN_SOURCE FILENAME BIN_SOURCE_BASENAME)
  string(REPLACE ".c" "" BIN_NAME ${BIN_SOURCE_BASENAME})
  add_executable(${BIN_NAME} ${BIN_SOURCE})
  target_include_directories(${BIN_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  target_link_libraries(${BIN_NAME} rogg)
  install(TARGETS ${BIN_NAME} RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endforeach()

install(FILES rogg.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/rogg.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: rogg
Description: Small library for manipulating Ogg streams in memory
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lrogg
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/rogg.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
