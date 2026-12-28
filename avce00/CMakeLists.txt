cmake_minimum_required(VERSION 3.16)
project(avce00 VERSION 2.0.0 LANGUAGES C)

include(GNUInstallDirs)

add_compile_definitions(CPL_LSB AVC_MAP_TYPE40_TO_DOUBLE)

add_library(avc SHARED
	avc_e00read.c
	avc_e00write.c
	avc_rawbin.c
	avc_bin.c
	avc_binwr.c
	avc_e00gen.c
	avc_e00parse.c
	avc_misc.c
	cpl_error.c
	cpl_conv.c
	cpl_vsisimple.c
	cpl_string.c
	cpl_dir.c
	avc_mbyte.c
	dbfopen.c
)
set_target_properties(avc PROPERTIES
	VERSION 0.0.0
	SOVERSION 0
)

foreach(prog IN ITEMS avcimport avcexport avcdelete avctest)
	add_executable(${prog} ${prog}.c)
	target_link_libraries(${prog} PRIVATE avc)
	install(TARGETS ${prog} RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endforeach()

add_executable(avcwrite ex_avcwrite.c)
target_link_libraries(avcwrite PRIVATE avc)
install(TARGETS avcwrite RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(TARGETS avc
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES
	avc.h
	avc_mbyte.h
	cpl_error.h
	cpl_port.h
	cpl_conv.h
	cpl_vsi.h
	cpl_string.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/avce00
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/avce00.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: avce00
Description: Arc/Info (binary) Vector Coverage <-> E00 Library
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lavc
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/avce00.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
