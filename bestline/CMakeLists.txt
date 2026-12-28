cmake_minimum_required(VERSION 3.28)
project(bestline
  VERSION 0
  DESCRIPTION "ANSI Standard X3.64 Teletypewriter Command Session Library"
  HOMEPAGE_URL "https://github.com/jart/bestline"
  LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

add_library(bestline SHARED bestline.c)
target_compile_definitions(bestline PRIVATE _GNU_SOURCE)
set_target_properties(bestline PROPERTIES SOVERSION 0)

install(TARGETS bestline
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES bestline.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/bestline.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: bestline
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lbestline
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/bestline.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

if(BUILD_TESTING)
  add_executable(test_bestline test_bestline.c)
  target_link_libraries(test_bestline PRIVATE bestline)
  add_test(NAME test_bestline COMMAND test_bestline)
endif()
