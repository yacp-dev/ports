cmake_minimum_required(VERSION 3.16)
project(gf256 VERSION 2 LANGUAGES CXX)

include(GNUInstallDirs)

add_library(gf256 SHARED gf256.cpp)
set_target_properties(gf256 PROPERTIES
	VERSION ${PROJECT_VERSION}
	SOVERSION 0
)
target_compile_options(gf256 PRIVATE -msse4.1)

install(TARGETS gf256
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES gf256.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/gf256.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: gf256
Description: Fast 8-bit Galois Field Math in C
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lgf256
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/gf256.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
