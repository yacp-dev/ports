cmake_minimum_required(VERSION 3.14)

project(tlsf
	VERSION 3.2
	LANGUAGES C
)

include(GNUInstallDirs)

add_library(tlsf SHARED tlsf.c)
set_target_properties(tlsf PROPERTIES SOVERSION 0)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/tlsf.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: tlsf
Description: Two Level Segregated Fit memory allocator
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -ltlsf
Cflags: -I\${includedir}
")

install(TARGETS tlsf
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(FILES tlsf.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/tlsf.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
