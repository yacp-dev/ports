cmake_minimum_required(VERSION 3.16)

project(ate-pairing LANGUAGES CXX)

include(GNUInstallDirs)

add_library(zm SHARED
    src/zm.cpp
    src/zm2.cpp
)

target_include_directories(zm
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_definitions(zm PRIVATE ATE_PAIRING_BUILD)

set_target_properties(zm PROPERTIES
    SOVERSION 0
)

install(TARGETS zm
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES
    include/bn.h
    include/zm.h
    include/zm2.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ate-pairing
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/ate-pairing.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: ate-pairing
Description: High-Speed Software Implementation of the Optimal Ate Pairing over Barreto-Naehrig Curves
Version: ${VERSION}
Libs: -L\${libdir} -lzm
Cflags: -I\${includedir}
")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/ate-pairing.pc"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

enable_testing()

foreach(name bench bn loop_test sample test_zm)
    add_executable(${name} test/${name}.cpp)
    target_link_libraries(${name} PRIVATE zm)
    add_test(NAME ${name} COMMAND ${name})
endforeach()

# bn and test_zm exit with 0 even when a check fails.
set_tests_properties(bn test_zm PROPERTIES
    PASS_REGULAR_EXPRESSION "err=0\\("
)
