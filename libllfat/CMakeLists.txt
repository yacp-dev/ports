cmake_minimum_required(VERSION 3.10)

# The version upstream's top-level Makefile sets
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/Makefile" _llfat_version REGEX "^VERSION=")
string(REGEX REPLACE "^VERSION=" "" _llfat_version "${_llfat_version}")

project(libllfat VERSION ${_llfat_version} LANGUAGES C)

include(GNUInstallDirs)
find_package(Iconv REQUIRED)

# llfat.h: the library's headers concatenated, as lib/Makefile does, with
# unit.h (which the others include) first and the includes of the
# uninstalled private headers left out
set(LLFAT_HEADER_PARTS
	llfat.h.header unit.h fs.h boot.h entry.h table.h directory.h
	reference.h inverse.h long.h complex.h debug.h
)
set(LLFAT_HEADER "${CMAKE_CURRENT_BINARY_DIR}/llfat.h")
file(WRITE "${LLFAT_HEADER}" "")
foreach(_part IN LISTS LLFAT_HEADER_PARTS)
	file(READ "${CMAKE_CURRENT_SOURCE_DIR}/lib/${_part}" _text)
	string(REGEX REPLACE "#include \"[^\"\n]*\"\n" "" _text "${_text}")
	file(APPEND "${LLFAT_HEADER}" "${_text}")
endforeach()

add_library(llfat SHARED
	lib/fs.c
	lib/boot.c
	lib/table.c
	lib/unit.c
	lib/entry.c
	lib/directory.c
	lib/reference.c
	lib/inverse.c
	lib/long.c
	lib/complex.c
)
target_include_directories(llfat PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}/lib"
	"${CMAKE_CURRENT_BINARY_DIR}"
)
target_link_libraries(llfat PRIVATE Iconv::Iconv)
set_target_properties(llfat PROPERTIES
	VERSION ${PROJECT_VERSION}
	SOVERSION 0
)

set(LLFAT_PROGRAMS fattest fatexample fatview fatshrink fattool fatbackup)
foreach(_prog IN LISTS LLFAT_PROGRAMS)
	add_executable(${_prog} tools/${_prog}.c)
	target_link_libraries(${_prog} PRIVATE llfat)
endforeach()

install(TARGETS llfat ${LLFAT_PROGRAMS}
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES "${LLFAT_HEADER}" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES
	docs/fattool.1 docs/fatshrink.1 docs/fatview.1 docs/fatbackup.1
	DESTINATION ${CMAKE_INSTALL_MANDIR}/man1
)
install(FILES docs/fat_lib.3 docs/fat_functions.3
	DESTINATION ${CMAKE_INSTALL_MANDIR}/man3
)
install(FILES docs/fat.5 DESTINATION ${CMAKE_INSTALL_MANDIR}/man5)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libllfat.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libllfat
Description: Library for low-level access to a FAT12/16/32 filesystem
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lllfat
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libllfat.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
