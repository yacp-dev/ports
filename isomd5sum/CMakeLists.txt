cmake_minimum_required(VERSION 3.16)

project(isomd5sum LANGUAGES C)

include(GNUInstallDirs)

find_path(POPT_INCLUDE_DIR popt.h REQUIRED)
find_library(POPT_LIBRARY popt REQUIRED)
find_package(Python3 REQUIRED COMPONENTS Development.Module Interpreter)

add_compile_definitions(
    _GNU_SOURCE=1
    _FILE_OFFSET_BITS=64
    _LARGEFILE_SOURCE=1
    _LARGEFILE64_SOURCE=1
)

add_library(checkisomd5 SHARED
    libcheckisomd5.c
    md5.c
    utilities.c
)
set_target_properties(checkisomd5 PROPERTIES
    VERSION 0.0.0
    SOVERSION 0
)

add_library(implantisomd5 SHARED
    libimplantisomd5.c
    md5.c
    utilities.c
)
set_target_properties(implantisomd5 PROPERTIES
    VERSION 0.0.0
    SOVERSION 0
)

add_executable(checkisomd5_bin checkisomd5.c)
set_target_properties(checkisomd5_bin PROPERTIES OUTPUT_NAME checkisomd5)
target_include_directories(checkisomd5_bin PRIVATE ${POPT_INCLUDE_DIR})
target_link_libraries(checkisomd5_bin PRIVATE checkisomd5 ${POPT_LIBRARY})

add_executable(implantisomd5_bin implantisomd5.c)
set_target_properties(implantisomd5_bin PROPERTIES OUTPUT_NAME implantisomd5)
target_include_directories(implantisomd5_bin PRIVATE ${POPT_INCLUDE_DIR})
target_link_libraries(implantisomd5_bin PRIVATE implantisomd5 ${POPT_LIBRARY})

Python3_add_library(pyisomd5sum MODULE pyisomd5sum.c)
target_link_libraries(pyisomd5sum PRIVATE checkisomd5 implantisomd5)

install(TARGETS checkisomd5_bin implantisomd5_bin
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(TARGETS checkisomd5 implantisomd5
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES libcheckisomd5.h libimplantisomd5.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(FILES checkisomd5.1 implantisomd5.1
    DESTINATION ${CMAKE_INSTALL_MANDIR}/man1
)

install(TARGETS pyisomd5sum
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}/python${Python3_VERSION_MAJOR}.${Python3_VERSION_MINOR}/site-packages"
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libcheckisomd5.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libcheckisomd5
Description: Utilities for working with md5sum implanted in ISO images
URL: https://github.com/rhinstaller/isomd5sum
Version: ${VERSION}
Cflags: -I\${includedir}
Libs: -L\${libdir} -lcheckisomd5
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libcheckisomd5.pc"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libimplantisomd5.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libimplantisomd5
Description: Utilities for working with md5sum implanted in ISO images
URL: https://github.com/rhinstaller/isomd5sum
Version: ${VERSION}
Cflags: -I\${includedir}
Libs: -L\${libdir} -limplantisomd5
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libimplantisomd5.pc"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
