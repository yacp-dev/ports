cmake_minimum_required(VERSION 3.5)
project(pak VERSION 0.3 LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

add_library(pak SHARED pak.c)
target_compile_definitions(pak PRIVATE PAK_NO_MAIN)
set_target_properties(pak PROPERTIES SOVERSION 0 VERSION 0.0.0)

if(BUILD_TESTING)
  add_executable(test_pak test_pak.c)
  target_include_directories(test_pak PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  target_link_libraries(test_pak PRIVATE pak)
  add_test(NAME test_pak COMMAND test_pak)
endif()

install(TARGETS pak
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES pak.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/pak.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: pak
Description: Quake 2 PAK file library
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lpak
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/pak.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
