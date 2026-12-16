cmake_minimum_required(VERSION 3.14)

project(sds
    VERSION 2.0.0
    LANGUAGES C
)

include(GNUInstallDirs)
include(CTest)

add_library(sds SHARED sds.c)
set_target_properties(sds PROPERTIES SOVERSION 0)

if(BUILD_TESTING)
    add_executable(sds-test sds.c)
    target_compile_definitions(sds-test PRIVATE SDS_TEST_MAIN)
    add_test(NAME sds-test COMMAND sds-test)
endif()

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/sds.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: sds
Description: Simple Dynamic Strings library
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lsds
Cflags: -I\${includedir}
")

install(TARGETS sds
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(FILES sds.h sdsalloc.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/sds.pc"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
