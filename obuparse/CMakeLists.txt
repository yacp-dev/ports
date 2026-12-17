cmake_minimum_required(VERSION 3.28)
project(obuparse VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)

add_library(obuparse SHARED obuparse.c)
set_target_properties(obuparse PROPERTIES SOVERSION 2)
install(TARGETS obuparse
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

add_executable(obudump tools/obudump.c tools/json.c)
target_include_directories(obudump PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(obudump obuparse)
install(TARGETS obudump RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(FILES obuparse.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/obuparse.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: obuparse
Description: Simple and portable single file AV1 OBU parser
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lobuparse
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/obuparse.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
