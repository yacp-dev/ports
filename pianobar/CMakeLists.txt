cmake_minimum_required(VERSION 3.16)
project(pianobar VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBAV REQUIRED IMPORTED_TARGET libavcodec libavformat libavutil libavfilter)
pkg_check_modules(LIBCURL REQUIRED IMPORTED_TARGET libcurl)
pkg_check_modules(LIBJSONC REQUIRED IMPORTED_TARGET json-c)
pkg_check_modules(LIBAO REQUIRED IMPORTED_TARGET ao)

find_package(Threads REQUIRED)
find_library(GCRYPT_LIBRARY NAMES gcrypt REQUIRED)
find_path(GCRYPT_INCLUDE_DIR NAMES gcrypt.h REQUIRED)
find_library(M_LIBRARY NAMES m)

add_library(piano SHARED
	src/libpiano/crypt.c
	src/libpiano/piano.c
	src/libpiano/request.c
	src/libpiano/response.c
	src/libpiano/list.c
)
set_target_properties(piano PROPERTIES
	VERSION 0.0.0
	SOVERSION 0
)
target_include_directories(piano PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/src/libpiano
	${GCRYPT_INCLUDE_DIR}
)
target_link_libraries(piano PRIVATE
	PkgConfig::LIBCURL
	PkgConfig::LIBJSONC
	${GCRYPT_LIBRARY}
)

add_executable(pianobar
	src/main.c
	src/debug.c
	src/player.c
	src/settings.c
	src/terminal.c
	src/ui_act.c
	src/ui.c
	src/ui_readline.c
	src/ui_dispatch.c
)
target_include_directories(pianobar PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/src/libpiano
	${GCRYPT_INCLUDE_DIR}
)
target_link_libraries(pianobar PRIVATE
	piano
	Threads::Threads
	PkgConfig::LIBAV
	PkgConfig::LIBCURL
	PkgConfig::LIBJSONC
	PkgConfig::LIBAO
	${GCRYPT_LIBRARY}
)
if(M_LIBRARY)
	target_link_libraries(pianobar PRIVATE ${M_LIBRARY})
endif()

install(TARGETS piano
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES src/libpiano/piano.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(TARGETS pianobar
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(FILES contrib/pianobar.1
	DESTINATION ${CMAKE_INSTALL_MANDIR}/man1
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/piano.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: piano
Description: Library to interface with Pandora radio
Version: ${PROJECT_VERSION}
Requires.private: libcurl json-c
Libs: -L\${libdir} -lpiano
Libs.private: -lgcrypt
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/piano.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
