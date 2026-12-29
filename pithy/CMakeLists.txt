cmake_minimum_required(VERSION 3.16)
project(pithy
  VERSION 0
  DESCRIPTION "Fast compression / decompression library"
  HOMEPAGE_URL "https://github.com/johnezang/pithy"
  LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

add_library(pithy SHARED pithy.c)
set_target_properties(pithy PROPERTIES SOVERSION 0)

install(TARGETS pithy
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES pithy.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/pithy.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: pithy
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lpithy
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/pithy.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

if(BUILD_TESTING)
  add_executable(test_pithy test_pithy.c)
  target_link_libraries(test_pithy PRIVATE pithy)
  add_test(NAME test_pithy COMMAND test_pithy)
endif()
