cmake_minimum_required(VERSION 3.28)
project(sais-lite-lcp
  VERSION 0.0.1
  DESCRIPTION "Induced Suffix Array with LCP construction"
  HOMEPAGE_URL "https://github.com/elventear/sais-lite-lcp"
  LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

add_library(sais-lite-lcp SHARED sais.c)
set_target_properties(sais-lite-lcp PROPERTIES SOVERSION 0)

install(TARGETS sais-lite-lcp
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES sais.h sais.hxx
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/sais-lite-lcp.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: sais-lite-lcp
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lsais-lite-lcp
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/sais-lite-lcp.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
