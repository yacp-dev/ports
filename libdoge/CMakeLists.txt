cmake_minimum_required(VERSION 3.28)
project(libdoge
  VERSION 0
  DESCRIPTION "Library for integrating doge into C/C++ applications"
  HOMEPAGE_URL "https://github.com/sudowned/libdoge"
  LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

add_library(libdoge SHARED libdoge.c)
set_target_properties(libdoge PROPERTIES
  OUTPUT_NAME doge
  SOVERSION 1)

add_executable(doge doge.c)
target_link_libraries(doge PRIVATE libdoge)

install(TARGETS libdoge doge
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES libdoge.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libdoge.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libdoge
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -ldoge
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libdoge.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

if(BUILD_TESTING)
  add_test(NAME doge COMMAND doge)
  add_test(NAME doge-dark COMMAND doge -dark)
endif()
