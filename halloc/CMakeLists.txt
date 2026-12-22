cmake_minimum_required(VERSION 3.16)

project(halloc VERSION 1.2.3 LANGUAGES C)

include(GNUInstallDirs)

add_library(halloc SHARED
	src/halloc.c
)

target_include_directories(halloc
	PUBLIC
		${CMAKE_CURRENT_SOURCE_DIR}
	PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/src
)

set_target_properties(halloc PROPERTIES
	VERSION 0
	SOVERSION 0
)

install(TARGETS halloc
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES halloc.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/halloc.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: halloc
Description: Hierarchical Allocator for C
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lhalloc
Cflags: -I\${includedir}
")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/halloc.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
