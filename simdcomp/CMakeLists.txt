cmake_minimum_required(VERSION 3.28)
project(simdcomp
  VERSION 0.1.1
  DESCRIPTION "C library for compressing lists of integers using binary packing"
  HOMEPAGE_URL "https://github.com/fast-pack/simdcomp"
  LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

add_library(simdcomp SHARED
  src/avx512bitpacking.c
  src/avxbitpacking.c
  src/simdbitpacking.c
  src/simdcomputil.c
  src/simdfor.c
  src/simdintegratedbitpacking.c
  src/simdpackedsearch.c
  src/simdpackedselect.c
)
target_include_directories(simdcomp PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/simdcomp>
)
set_target_properties(simdcomp PROPERTIES
  SOVERSION 0
  VERSION 0.0.0
)

install(TARGETS simdcomp
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES
  include/avx512bitpacking.h
  include/avxbitpacking.h
  include/portability.h
  include/simdbitpacking.h
  include/simdcomp.h
  include/simdcomputil.h
  include/simdfor.h
  include/simdintegratedbitpacking.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/simdcomp
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/simdcomp.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: simdcomp
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lsimdcomp
Cflags: -I\${includedir}/simdcomp
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/simdcomp.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

if(BUILD_TESTING)
  foreach(test_name IN ITEMS unit unit_chars)
    add_executable(${test_name} tests/${test_name}.c)
    target_link_libraries(${test_name} PRIVATE simdcomp)
    add_test(NAME ${test_name} COMMAND ${test_name})
  endforeach()
endif()
