cmake_minimum_required(VERSION 3.28)
project(chachapoly
  VERSION 0
  DESCRIPTION "RFC 7539 compliant ChaCha20-Poly1305 AEAD implementation"
  HOMEPAGE_URL "https://github.com/grigorig/chachapoly"
  LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

add_library(chachapoly SHARED chacha.c chachapoly.c poly1305.c)
set_target_properties(chachapoly PROPERTIES SOVERSION 0)

install(TARGETS chachapoly
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES chacha.h chachapoly.h poly1305.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/chachapoly)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/chachapoly.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: chachapoly
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lchachapoly
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/chachapoly.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

if(BUILD_TESTING)
  add_executable(chachapoly-test chachapoly-test.c)
  target_link_libraries(chachapoly-test PRIVATE chachapoly)
  add_test(NAME chachapoly-test COMMAND chachapoly-test)
  # main() always exits 0; CHACHAPOLY_OK is 0, so check the printed results.
  set_tests_properties(chachapoly-test PROPERTIES
    PASS_REGULAR_EXPRESSION "rfc7539 = 0\r?\nauth_only = 0")
endif()
