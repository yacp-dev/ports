cmake_minimum_required(VERSION 3.28)
project(picohttpparser
  VERSION ${VERSION}
  DESCRIPTION "Tiny HTTP parser"
  HOMEPAGE_URL "https://github.com/h2o/picohttpparser")

include(GNUInstallDirs)
include(CTest)

add_library(picohttpparser SHARED picohttpparser.c)
set_target_properties(picohttpparser PROPERTIES SOVERSION ${PROJECT_VERSION_MAJOR})

add_executable(test-bin test.c picotest/picotest.c)
target_link_libraries(test-bin picohttpparser)
add_test(test-bin test-bin)

install(TARGETS picohttpparser
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES picohttpparser.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/picohttpparser.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: picohttpparser
Description: Tiny HTTP parser
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lpicohttpparser
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/picohttpparser.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
