cmake_minimum_required(VERSION 3.16)
project(gopt VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)

add_library(gopt SHARED gopt.c gopt-errors.c)
set_target_properties(gopt PROPERTIES SOVERSION 0)

install(TARGETS gopt
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES gopt.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

add_executable(gopt-usage gopt-usage.c)
target_link_libraries(gopt-usage PRIVATE gopt)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/gopt.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: gopt
Description: Functions for parsing POSIX and GNU style command line arguments
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lgopt
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/gopt.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
