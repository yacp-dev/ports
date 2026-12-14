cmake_minimum_required(VERSION 3.10)
project(tabixpp LANGUAGES CXX)

include(GNUInstallDirs)

find_package(PkgConfig REQUIRED)
pkg_check_modules(HTSLIB REQUIRED IMPORTED_TARGET htslib)

add_library(tabix SHARED tabix.cpp)
set_target_properties(tabix PROPERTIES
    SOVERSION 1
)
target_compile_definitions(tabix PRIVATE _FILE_OFFSET_BITS=64 _USE_KNETFILE)
target_link_libraries(tabix PUBLIC PkgConfig::HTSLIB)

add_executable(tabix++ main.cpp)
target_compile_definitions(tabix++ PRIVATE _FILE_OFFSET_BITS=64 _USE_KNETFILE)
target_link_libraries(tabix++ PRIVATE tabix)

install(TARGETS tabix
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(TARGETS tabix++
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(FILES tabix.hpp
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/tabixpp.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: tabixpp
Description: C++ wrapper to tabix indexer
Version: ${VERSION}
Requires: htslib
Libs: -L\${libdir} -ltabix
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/tabixpp.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
