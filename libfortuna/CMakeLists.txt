cmake_minimum_required(VERSION 3.28)
project(libfortuna
  VERSION 0
  DESCRIPTION "Fortuna PRNG Library"
  HOMEPAGE_URL "https://github.com/waitman/libfortuna"
  LANGUAGES C)

include(CheckIncludeFile)
include(CTest)
include(GNUInstallDirs)

check_include_file(malloc_np.h HAVE_MALLOC_NP_H)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/fortuna.def"
"EXPORTS
  fortuna_add_entropy
  fortuna_get_bytes
")

add_library(fortuna SHARED
  src/blf.c
  src/fortuna.c
  src/internal.c
  src/md5.c
  src/px.c
  src/random.c
  src/rijndael.c
  src/sha1.c
  src/sha2.c
  "${CMAKE_CURRENT_BINARY_DIR}/fortuna.def"
)
set_target_properties(fortuna PROPERTIES SOVERSION 0)
if(HAVE_MALLOC_NP_H)
  target_compile_definitions(fortuna PRIVATE HAVE_MALLOC_NP_H)
endif()

install(TARGETS fortuna
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES src/c.h src/fortuna.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/libfortuna)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libfortuna.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libfortuna
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lfortuna
Cflags: -I\${includedir}/libfortuna
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libfortuna.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

if(BUILD_TESTING)
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/test_fortuna.c"
"#include <stdio.h>
#include <string.h>
#include \"fortuna.h\"

int main(void) {
  const uint8 seed[32] = {1, 2, 3, 4};
  uint8 b1[32] = {0}, b2[32] = {0}, zeros[32] = {0};
  fortuna_add_entropy(seed, sizeof(seed));
  fortuna_get_bytes(sizeof(b1), b1);
  fortuna_get_bytes(sizeof(b2), b2);
  if (memcmp(b1, zeros, sizeof(b1)) == 0) {
    fprintf(stderr, \"b1 is all zeros\\n\");
    return 1;
  }
  if (memcmp(b1, b2, sizeof(b1)) == 0) {
    fprintf(stderr, \"b1 equals b2\\n\");
    return 1;
  }
  return 0;
}
")
  add_executable(test_fortuna "${CMAKE_CURRENT_BINARY_DIR}/test_fortuna.c")
  target_include_directories(test_fortuna PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
  target_link_libraries(test_fortuna PRIVATE fortuna)
  add_test(NAME test_fortuna COMMAND test_fortuna)
endif()
