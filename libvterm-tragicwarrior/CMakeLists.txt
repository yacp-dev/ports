cmake_minimum_required(VERSION 3.16)
project(libvterm-tragicwarrior VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GLIB2 REQUIRED IMPORTED_TARGET glib-2.0)
pkg_check_modules(NCURSES REQUIRED IMPORTED_TARGET ncurses)

add_library(vterm-tragicwarrior SHARED
	vterm.c
	vterm_colors.c
	vterm_csi.c
	vterm_csi_CUP.c
	vterm_csi_CUx.c
	vterm_csi_DCH.c
	vterm_csi_DECSTBM.c
	vterm_csi_DL.c
	vterm_csi_ECH.c
	vterm_csi_ED.c
	vterm_csi_EL.c
	vterm_csi_ICH.c
	vterm_csi_IL.c
	vterm_csi_RESTORECUR.c
	vterm_csi_SAVECUR.c
	vterm_csi_SGR.c
	vterm_dec_RM.c
	vterm_dec_SM.c
	vterm_erase.c
	vterm_escape.c
	vterm_misc.c
	vterm_read.c
	vterm_render.c
	vterm_resize.c
	vterm_scroll.c
	vterm_wnd.c
	vterm_write.c
)
set_target_properties(vterm-tragicwarrior PROPERTIES SOVERSION 0)
target_compile_definitions(vterm-tragicwarrior PRIVATE _REENTRANT)
target_compile_options(vterm-tragicwarrior PRIVATE -Wall)
target_link_libraries(vterm-tragicwarrior PRIVATE PkgConfig::GLIB2 PkgConfig::NCURSES)

install(TARGETS vterm-tragicwarrior
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES vterm.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}

Name: ${PROJECT_NAME}
Description: Terminal emulator library
Version: ${PROJECT_VERSION}
Requires: glib-2.0 ncurses
Libs: -L\${libdir} -lvterm-tragicwarrior
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
