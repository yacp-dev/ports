cmake_minimum_required(VERSION 3.16)
project(json-parser VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)

add_library(jsonparser SHARED json.c)
set_target_properties(jsonparser PROPERTIES
	SOVERSION 1
	VERSION ${PROJECT_VERSION}
)
target_link_libraries(jsonparser PRIVATE m)

install(TARGETS jsonparser
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES json.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/json-parser)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/json-parser.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: json-parser
Description: Very low footprint JSON parser written in portable ANSI C
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -ljsonparser
Cflags: -I\${includedir}/json-parser
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/json-parser.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

enable_testing()
add_executable(test_json tests/test.c)
target_include_directories(test_json PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(test_json PRIVATE jsonparser)
add_test(NAME test_json COMMAND test_json WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/tests)

add_executable(test_overflow tests/overflow.c)
target_include_directories(test_overflow PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
add_test(NAME test_overflow COMMAND test_overflow)
