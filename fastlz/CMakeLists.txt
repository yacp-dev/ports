cmake_minimum_required(VERSION 3.28)
project(fastlz
  VERSION 0.5.0
  DESCRIPTION "Free, open-source, portable real-time compression library"
  HOMEPAGE_URL "https://github.com/ariya/FastLZ"
  LANGUAGES C)

include(GNUInstallDirs)

add_library(fastlz SHARED fastlz.c)
target_include_directories(fastlz PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>)
set_target_properties(fastlz PROPERTIES SOVERSION 0)

add_executable(6pack examples/6pack.c)
target_link_libraries(6pack PRIVATE fastlz)

add_executable(6unpack examples/6unpack.c)
target_link_libraries(6unpack PRIVATE fastlz)

install(TARGETS fastlz 6pack 6unpack
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES fastlz.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/fastlz.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: fastlz
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lfastlz
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/fastlz.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
