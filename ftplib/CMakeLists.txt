cmake_minimum_required(VERSION 3.5...3.30)
project(ftplib VERSION 4.0 LANGUAGES C)

include(GNUInstallDirs)

add_library(ftp SHARED src/ftplib.c)
set_target_properties(ftp PROPERTIES
    OUTPUT_NAME ftp
    SOVERSION 4
    VERSION 4.0.0
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)
target_include_directories(ftp PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

add_executable(qftp src/qftp.c)
target_link_libraries(qftp PRIVATE ftp)

install(TARGETS ftp qftp
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES src/ftplib.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/ftplib.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: ftplib
Description: Set of routines that implement the FTP protocol
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lftp
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/ftplib.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
