cmake_minimum_required(VERSION 3.28)
project(libcredid
  VERSION 0.3.5
  DESCRIPTION "Credid client API implementation"
  HOMEPAGE_URL "https://github.com/Credid/libcredid-client")

include(GNUInstallDirs)

file(GLOB_RECURSE LIB_SOURCES credid.c)
add_library(credid SHARED "${LIB_SOURCES}")
set_target_properties(credid PROPERTIES SOVERSION 0)
install(TARGETS credid
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES credid.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

add_executable(credid-test test.c)
target_link_libraries(credid-test credid)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libcredid.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libcredid
Description: Credid client API implementation
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lcredid
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libcredid.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
