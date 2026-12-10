cmake_minimum_required(VERSION 3.28)

# The version schrift.c reports, so a bump never has to touch this file
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/schrift.c" _schrift_version
	REGEX "^#define SCHRIFT_VERSION ")
string(REGEX REPLACE "^#define SCHRIFT_VERSION \"([^\"]+)\"" "\\1"
	_schrift_version "${_schrift_version}")

project(libschrift
  VERSION ${_schrift_version}
  DESCRIPTION "Lightweight TrueType font rendering library"
  HOMEPAGE_URL "https://github.com/tomolt/libschrift")

include(GNUInstallDirs)
include(CTest)

add_library(schrift SHARED "schrift.c")
set_target_properties(schrift PROPERTIES SOVERSION 0)

install(TARGETS schrift
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

# demo.c is an X11 sample that isn't installed: leaving it out keeps X11
# out of BUILD_REQUIRES for a font library
add_executable(stress "stress.c")
target_include_directories(stress PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(stress PRIVATE schrift)

install(FILES schrift.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(FILES schrift.3 DESTINATION ${CMAKE_INSTALL_MANDIR}/man3)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libschrift.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libschrift
Description: A lightweight TrueType font rendering library
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lschrift
Libs.private: -lm
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libschrift.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
