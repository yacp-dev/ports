cmake_minimum_required(VERSION 3.14)

project(fjcore
    VERSION ${FJCORE_VERSION}
    LANGUAGES CXX Fortran
)

include(GNUInstallDirs)

add_library(fjcore SHARED fjcore.cc fjcorefortran.cc)
set_target_properties(fjcore PROPERTIES SOVERSION 0)

add_executable(fjcore-test 01-basic.cc)
target_link_libraries(fjcore-test PRIVATE fjcore)

add_executable(fjcore-fortran-example fjcore_fortran_example.f)
target_link_libraries(fjcore-fortran-example PRIVATE fjcore)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/fjcore.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: fjcore
Description: Lightweight access to the core FastJet functionality
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lfjcore
Cflags: -I\${includedir}
")

install(TARGETS fjcore fjcore-test fjcore-fortran-example
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(FILES fjcore.hh DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES single-event.dat DESTINATION ${CMAKE_INSTALL_DATADIR}/fjcore)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/fjcore.pc"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
