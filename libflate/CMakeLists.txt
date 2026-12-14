cmake_minimum_required(VERSION 3.5)
project(libflate VERSION 2.0.2 LANGUAGES C)

include(GNUInstallDirs)

add_library(flate SHARED flate.c)
set_target_properties(flate PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
)

add_executable(checktpl checktpl.c)
target_link_libraries(checktpl PRIVATE flate)

install(TARGETS flate
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES flate.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libflate.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libflate
Description: Template library used to deal with html code in CGI applications
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lflate
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libflate.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
