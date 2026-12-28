cmake_minimum_required(VERSION 3.16)
project(base91 VERSION 0.6.0 LANGUAGES C)

include(GNUInstallDirs)

add_library(base91 SHARED
	base91.c
)
set_target_properties(base91 PROPERTIES
	VERSION 0.0.0
	SOVERSION 0
)

add_executable(base91_cli
	cli.c
)
set_target_properties(base91_cli PROPERTIES
	OUTPUT_NAME base91
)
target_link_libraries(base91_cli PRIVATE base91)

install(TARGETS base91
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(TARGETS base91_cli
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(FILES base91.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
install(FILES base91.1
	DESTINATION ${CMAKE_INSTALL_MANDIR}/man1
)
install(CODE "
	execute_process(COMMAND \"\${CMAKE_COMMAND}\" -E create_symlink
		\"base91${CMAKE_EXECUTABLE_SUFFIX}\"
		\"\$ENV{DESTDIR}${CMAKE_INSTALL_FULL_BINDIR}/b91enc\")
	execute_process(COMMAND \"\${CMAKE_COMMAND}\" -E create_symlink
		\"base91${CMAKE_EXECUTABLE_SUFFIX}\"
		\"\$ENV{DESTDIR}${CMAKE_INSTALL_FULL_BINDIR}/b91dec\")
")

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/base91.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: base91
Description: Advanced method for encoding binary data as ASCII characters
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lbase91
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/base91.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
