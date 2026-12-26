cmake_minimum_required(VERSION 3.16)
project(ezxml VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)

add_library(ezxml SHARED ezxml.c)
set_target_properties(ezxml PROPERTIES
	SOVERSION 0
	VERSION ${PROJECT_VERSION}
)

install(TARGETS ezxml
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES ezxml.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/ezxml.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: ezxml
Description: XML Parsing C Library
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lezxml
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/ezxml.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
