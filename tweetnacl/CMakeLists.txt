cmake_minimum_required(VERSION 3.10)
project(tweetnacl VERSION 20140427 LANGUAGES C)

include(GNUInstallDirs)

add_library(tweetnacl SHARED tweetnacl.c)
set_target_properties(tweetnacl PROPERTIES
	SOVERSION 0
	VERSION 0.0.0
)

install(TARGETS tweetnacl
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES tweetnacl.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/tweetnacl.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: tweetnacl
Description: The world's first auditable high-security cryptographic library
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -ltweetnacl
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/tweetnacl.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
