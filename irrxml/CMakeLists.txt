cmake_minimum_required(VERSION 3.16)

project(irrxml LANGUAGES CXX)

include(GNUInstallDirs)

add_library(irrxml SHARED
    src/irrXML.cpp
)

target_include_directories(irrxml
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/irrxml>
)

set_target_properties(irrxml PROPERTIES
    SOVERSION 0
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

install(TARGETS irrxml
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES
    src/CXMLReaderImpl.h
    src/fast_atof.h
    src/heapsort.h
    src/irrArray.h
    src/irrString.h
    src/irrTypes.h
    src/irrXML.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/irrxml
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/irrxml.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: irrxml
Description: Simple and fast open source xml parser for C++
Version: ${VERSION}
Libs: -L\${libdir} -lirrxml
Cflags: -I\${includedir}/irrxml
")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/irrxml.pc"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

enable_testing()
add_executable(irrxml_test example/test.cpp)
target_link_libraries(irrxml_test PRIVATE irrxml)
add_test(
    NAME irrxml_test
    COMMAND irrxml_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/example
)
