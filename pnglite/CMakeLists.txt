cmake_minimum_required(VERSION 3.16)
project(pnglite
	VERSION ${VERSION}
	DESCRIPTION "Lightweight PNG C library"
	LANGUAGES C
)

include(GNUInstallDirs)

find_package(ZLIB REQUIRED)

add_library(pnglite SHARED pnglite.c)
set_target_properties(pnglite PROPERTIES SOVERSION 0)
target_link_libraries(pnglite PRIVATE ZLIB::ZLIB)

install(TARGETS pnglite
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES pnglite.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/pnglite.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: pnglite
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Requires.private: zlib
Libs: -L\${libdir} -lpnglite
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/pnglite.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
