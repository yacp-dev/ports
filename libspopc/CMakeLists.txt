cmake_minimum_required(VERSION 3.16)

project(libspopc LANGUAGES C)

include(GNUInstallDirs)

find_package(OpenSSL REQUIRED)

add_library(spopc SHARED
	session.c
	queries.c
	parsing.c
	format.c
	objects.c
	libspopc.c
	mutex.c
)

target_compile_definitions(spopc
	PRIVATE
		USE_SSL
		_REENTRANT
		USE_SEM
)

target_link_libraries(spopc
	PRIVATE
		OpenSSL::SSL
		OpenSSL::Crypto
)

set_target_properties(spopc PROPERTIES
	VERSION 0
	SOVERSION 0
)

install(TARGETS spopc
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES libspopc.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libspopc.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libspopc
Description: Simple pop3 mail client library
Version: ${VERSION}
Libs: -L\${libdir} -lspopc
Cflags: -I\${includedir}
")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libspopc.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
