cmake_minimum_required(VERSION 3.16)

project(trlan LANGUAGES Fortran)

include(GNUInstallDirs)

find_package(BLAS REQUIRED)
find_package(LAPACK REQUIRED)

set(CMAKE_Fortran_MODULE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/mod")

add_library(trlan SHARED
    SRC/dsort2.f
    SRC/trl_info.f90
    SRC/dstqrb.f
    SRC/trlcore.f90
    SRC/trlan.f90
    SRC/restart.f90
    SRC/trlaux.f90
    SRC/trlan77.f90
    SRC/trl_comm_none.f90
)
set_target_properties(trlan PROPERTIES SOVERSION 0)
target_link_libraries(trlan PRIVATE ${LAPACK_LIBRARIES} ${BLAS_LIBRARIES})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/trlan.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: trlan
Description: Thick-restart Lanczos method for eigenproblems
Version: ${VERSION}
Requires.private: blas lapack
Libs: -L\${libdir} -ltrlan
Cflags: -I\${includedir}
")

install(TARGETS trlan
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(DIRECTORY "${CMAKE_Fortran_MODULE_DIRECTORY}/"
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.mod"
)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/trlan.pc"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
