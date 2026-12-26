cmake_minimum_required(VERSION 3.16)
project(kplot VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)
include(CheckSymbolExists)

find_package(PkgConfig REQUIRED)
pkg_check_modules(CAIRO REQUIRED IMPORTED_TARGET cairo)

check_symbol_exists(reallocarray "stdlib.h" HAVE_REALLOCARRAY)
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/compat.pre.h" COMPAT_PRE)
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/compat.post.h" COMPAT_POST)
if(HAVE_REALLOCARRAY)
	set(COMPAT_DEFS "#define HAVE_REALLOCARRAY\n")
else()
	set(COMPAT_DEFS "")
endif()
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/compat.h"
	"${COMPAT_PRE}${COMPAT_DEFS}${COMPAT_POST}")

add_library(kplot SHARED
	array.c
	border.c
	bucket.c
	buffer.c
	colours.c
	draw.c
	grid.c
	hist.c
	label.c
	kdata.c
	kplot.c
	margin.c
	mean.c
	plotctx.c
	reallocarray.c
	stddev.c
	tic.c
	vector.c
)
set_target_properties(kplot PROPERTIES
	VERSION ${PROJECT_VERSION}
	SOVERSION 0
)
target_include_directories(kplot
	PRIVATE
		"${CMAKE_CURRENT_BINARY_DIR}"
		"${CMAKE_CURRENT_SOURCE_DIR}"
)
target_link_libraries(kplot PRIVATE PkgConfig::CAIRO)

install(TARGETS kplot
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES kplot.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(GLOB MAN_PAGES "${CMAKE_CURRENT_SOURCE_DIR}/man/*.3")
install(FILES ${MAN_PAGES} DESTINATION ${CMAKE_INSTALL_MANDIR}/man3)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/kplot.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: kplot
Description: Cairo plotting library
Version: ${PROJECT_VERSION}
Requires: cairo
Libs: -L\${libdir} -lkplot
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/kplot.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
