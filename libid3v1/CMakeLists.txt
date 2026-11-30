cmake_minimum_required(VERSION 3.28)
project(libid3v1
  VERSION 0.2
  DESCRIPTION "Library for parsing ID3v1 and ID3v1.1 tags"
  HOMEPAGE_URL "https://github.com/dottedmag/libid3v1")

include(GNUInstallDirs)

add_library(id3v1 SHARED libid3v1.c)
set_target_properties(id3v1 PROPERTIES SOVERSION 0)
install(TARGETS id3v1
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

add_executable(showtag showtag.c)
target_link_libraries(showtag id3v1)
install(TARGETS showtag RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(FILES libid3v1.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libid3v1.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libid3v1
Description: Library for parsing ID3v1 and ID3v1.1 tags
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lid3v1
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libid3v1.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
