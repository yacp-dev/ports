cmake_minimum_required(VERSION 3.28)
project(lipify
  VERSION 0.4
  DESCRIPTION "C library for https://api.ipify.org"
  HOMEPAGE_URL "https://github.com/troglobit/lipify")

include(GNUInstallDirs)
include(CTest)

add_library(ipify SHARED "ipify.c")
target_compile_definitions(ipify PRIVATE
  PACKAGE_NAME="${PROJECT_NAME}"
  PACKAGE_VERSION="${PROJECT_VERSION}")
set_target_properties(ipify PROPERTIES SOVERSION 1)

install(TARGETS ipify
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

add_executable(main "main.c")
target_include_directories(main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(main PRIVATE ipify)
set_target_properties(main PROPERTIES OUTPUT_NAME ipify)
install(TARGETS main RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(FILES ipify.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/lipify.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: lipify
Description: C library for https://api.ipify.org
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lipify
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/lipify.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
