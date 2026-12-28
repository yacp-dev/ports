cmake_minimum_required(VERSION 3.10)
project(fibsrch VERSION 1.1 LANGUAGES C)

include(GNUInstallDirs)

add_library(fibsrch SHARED fibsrch.c)
set_target_properties(fibsrch PROPERTIES
  VERSION 0.0.0
  SOVERSION 0
)

install(TARGETS fibsrch
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES fibsrch.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/fibsrch.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: fibsrch
Description: Fibonaccian search in C
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lfibsrch
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/fibsrch.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

enable_testing()
add_executable(fibsrch_test fibsrch_test.c)
target_link_libraries(fibsrch_test PRIVATE fibsrch)
add_test(NAME fibsrch_test COMMAND fibsrch_test)
