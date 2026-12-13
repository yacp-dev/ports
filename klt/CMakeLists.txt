cmake_minimum_required(VERSION 3.10)
project(klt LANGUAGES C)

include(GNUInstallDirs)

add_library(klt SHARED
    convolve.c
    error.c
    pnmio.c
    pyramid.c
    selectGoodFeatures.c
    storeFeatures.c
    trackFeatures.c
    klt.c
    klt_util.c
    writeFeatures.c
)
set_target_properties(klt PROPERTIES
    OUTPUT_NAME klt
    SOVERSION 1
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)
target_link_libraries(klt PRIVATE m)

install(TARGETS klt
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(FILES
    base.h
    convolve.h
    error.h
    klt.h
    klt_util.h
    pnmio.h
    pyramid.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/klt
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/klt.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: klt
Description: Implementation of the Kanade-Lucas-Tomasi feature tracker
Version: ${VERSION}
Libs: -L\${libdir} -lklt
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/klt.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
