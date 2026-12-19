cmake_minimum_required(VERSION 3.16)
project(cgi-util VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)

add_library(cgi-util SHARED cgi-util.c)
set_target_properties(cgi-util PROPERTIES SOVERSION 2)

install(TARGETS cgi-util
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES cgi-util.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/cgi-util.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: cgi-util
Description: C library for creating CGI programs
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lcgi-util
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/cgi-util.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
