cmake_minimum_required(VERSION 3.16)

project(libb64 VERSION 1.2.1 LANGUAGES C CXX)

include(GNUInstallDirs)

add_library(libb64 SHARED
	src/cdecode.c
	src/cencode.c
)
target_include_directories(libb64
	PUBLIC
		${CMAKE_CURRENT_SOURCE_DIR}/include
)
set_target_properties(libb64 PROPERTIES
	OUTPUT_NAME b64
	VERSION 0.0.0
	SOVERSION 0
)

add_executable(b64 base64/base64.cc)
target_compile_definitions(b64 PRIVATE BUFFERSIZE=16777216)
target_link_libraries(b64 PRIVATE libb64)

enable_testing()
add_executable(c-example1 examples/c-example1.c)
target_link_libraries(c-example1 PRIVATE libb64)
add_test(NAME c-example1 COMMAND c-example1)

add_executable(c-example2 examples/c-example2.c)
target_link_libraries(c-example2 PRIVATE libb64)

install(TARGETS libb64 b64
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES
	include/b64/cdecode.h
	include/b64/cencode.h
	include/b64/decode.h
	include/b64/encode.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/b64
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libb64.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libb64
Description: Base64 Encoding/Decoding Routines
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lb64
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libb64.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
