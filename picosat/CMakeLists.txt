cmake_minimum_required(VERSION 3.28)
project(picosat
  VERSION 965
  DESCRIPTION "SAT solver"
  HOMEPAGE_URL "https://fmv.jku.at/picosat/")

include(GNUInstallDirs)
include(CTest)

add_library(libpicosat SHARED picosat.c version.c)
set_target_properties(libpicosat PROPERTIES SOVERSION 1 OUTPUT_NAME picosat)

add_executable(picosat app.c main.c)
target_link_libraries(picosat libpicosat)
add_executable(picomcs picomcs.c)
target_link_libraries(picomcs libpicosat)
add_executable(picomus picomus.c)
target_link_libraries(picomus libpicosat)
add_executable(picogcnf picogcnf.c)
target_link_libraries(picogcnf libpicosat)

install(TARGETS libpicosat
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(TARGETS picosat picomcs picomus picogcnf
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(FILES picosat.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/picosat.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: picosat
Description: SAT solver
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lpicosat
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/picosat.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
