cmake_minimum_required(VERSION 3.16)
project(libss7 VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/version.c"
"/*
 * version.c
 * Automatically generated
 */

#include \"libss7.h\"

static const char ss7_version[] = \"${PROJECT_VERSION}\";

const char *ss7_get_version(void)
{
	return ss7_version;
}
")

add_library(ss7 SHARED
	isup.c
	mtp2.c
	mtp3.c
	ss7.c
	ss7_sched.c
	"${CMAKE_CURRENT_BINARY_DIR}/version.c"
)
target_include_directories(ss7 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
set_target_properties(ss7 PROPERTIES
	SOVERSION 2
	VERSION 2.0.0
)

install(TARGETS ss7
	RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
	LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
	ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)
install(FILES libss7.h DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libss7.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libss7
Description: Implementation of Signaling System 7 (SS7)
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lss7
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libss7.pc"
	DESTINATION "${CMAKE_INSTALL_LIBDIR}/pkgconfig"
)
