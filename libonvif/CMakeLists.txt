cmake_minimum_required(VERSION 3.17)

project(libonvif VERSION ${VERSION} LANGUAGES C CXX)

include(GNUInstallDirs)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(LibXml2 REQUIRED)

# onvif-util/CMakeLists.txt forces a static library and installs nothing
add_library(libonvif SHARED
    libonvif/src/onvif.c
    libonvif/src/cencode.c
    libonvif/src/sha1.c)
set_target_properties(libonvif PROPERTIES
    OUTPUT_NAME onvif
    SOVERSION 1)
target_include_directories(libonvif PUBLIC
    libonvif/include
    ${LIBXML2_INCLUDE_DIRS})
target_link_libraries(libonvif PRIVATE ${LIBXML2_LIBRARIES})

add_executable(onvif-util onvif-util/src/onvif-util.cpp)
target_link_libraries(onvif-util PRIVATE libonvif)

install(TARGETS libonvif onvif-util
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES libonvif/include/onvif.h
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libonvif.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libonvif
Description: Client side implementation of the ONVIF specification
Version: ${PROJECT_VERSION}
Requires.private: libxml-2.0
Libs: -L\${libdir} -lonvif
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libonvif.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
