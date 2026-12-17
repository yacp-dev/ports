cmake_minimum_required(VERSION 3.5...3.30)
project(libcli VERSION 1.10.7 LANGUAGES C)

include(GNUInstallDirs)

add_library(cli SHARED libcli.c)
set_target_properties(cli PROPERTIES
    C_STANDARD 99
    OUTPUT_NAME cli
    SOVERSION 1.10
    VERSION ${PROJECT_VERSION}
)
target_link_libraries(cli PRIVATE crypt)

install(TARGETS cli
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES libcli.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libcli.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libcli
Description: Cisco style telnet command-line interface
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lcli
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libcli.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
