cmake_minimum_required(VERSION 3.5...3.30)
project(libdrawtext VERSION 0.6 LANGUAGES C)

include(GNUInstallDirs)

find_package(PkgConfig REQUIRED)
pkg_check_modules(FREETYPE2 REQUIRED IMPORTED_TARGET freetype2)
pkg_check_modules(GL REQUIRED IMPORTED_TARGET gl glu)
find_package(Threads REQUIRED)

add_library(drawtext SHARED
    src/draw.c
    src/drawgl.c
    src/drawrast.c
    src/font.c
    src/tpool.c
    src/utf8.c
)
set_target_properties(drawtext PROPERTIES
    OUTPUT_NAME drawtext
    SOVERSION 0
    VERSION 0.5
)
target_compile_definitions(drawtext PRIVATE USE_THREADS)
target_compile_options(drawtext PRIVATE -fcommon)
target_include_directories(drawtext PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_link_libraries(drawtext PRIVATE
    PkgConfig::FREETYPE2
    PkgConfig::GL
    Threads::Threads
    m
)

add_executable(font2glyphmap tools/font2glyphmap/src/font2glyphmap.c)
target_link_libraries(font2glyphmap PRIVATE drawtext)

install(TARGETS drawtext font2glyphmap
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES src/drawtext.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libdrawtext.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libdrawtext
Description: OpenGL text rendering library
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -ldrawtext
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libdrawtext.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
