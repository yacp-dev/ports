cmake_minimum_required(VERSION 3.16)
project(fdzipstream
  VERSION 2.5
  DESCRIPTION "Create ZIP archives in streaming fashion with simple, embeddable C code"
  HOMEPAGE_URL "https://github.com/CTrabant/fdzipstream"
  LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

find_package(ZLIB REQUIRED)

add_library(fdzipstream SHARED fdzipstream.c)
set_target_properties(fdzipstream PROPERTIES
  VERSION ${PROJECT_VERSION}
  SOVERSION ${PROJECT_VERSION_MAJOR})
target_compile_options(fdzipstream PRIVATE -Wall)
target_include_directories(fdzipstream PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_link_libraries(fdzipstream PRIVATE ZLIB::ZLIB)

add_executable(zipexample zipexample.c)
target_compile_options(zipexample PRIVATE -Wall)
target_link_libraries(zipexample PRIVATE fdzipstream)

add_executable(zipfiles zipfiles.c)
target_compile_options(zipfiles PRIVATE -Wall)
target_link_libraries(zipfiles PRIVATE fdzipstream)

if(BUILD_TESTING)
  add_executable(test_fdzipstream test_fdzipstream.c)
  target_compile_options(test_fdzipstream PRIVATE -Wall)
  target_link_libraries(test_fdzipstream PRIVATE fdzipstream ZLIB::ZLIB)
  add_test(NAME test_fdzipstream COMMAND test_fdzipstream)
endif()

install(TARGETS fdzipstream
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES fdzipstream.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/fdzipstream.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: fdzipstream
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Requires.private: zlib
Libs: -L\${libdir} -lfdzipstream
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/fdzipstream.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
