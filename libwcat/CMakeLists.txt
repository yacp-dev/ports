cmake_minimum_required(VERSION 3.16)
project(libwcat VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)

add_library(wcat SHARED watchcat.c)
set_target_properties(wcat PROPERTIES SOVERSION 0)

install(TARGETS wcat
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES watchcat.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libwcat.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libwcat
Description: Library for the watchcat software watchdog
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lwcat
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libwcat.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
