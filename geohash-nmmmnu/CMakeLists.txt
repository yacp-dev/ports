cmake_minimum_required(VERSION 3.28)
project(geohash-nmmmnu
  VERSION 0.0.0
  DESCRIPTION "Geohash implementation in C++"
  HOMEPAGE_URL "https://github.com/nmmmnu/geohash")

include(GNUInstallDirs)
include(CTest)

add_library(geohash-nmmmnu SHARED geohash.cc)
set_target_properties(geohash-nmmmnu PROPERTIES SOVERSION 0)

install(TARGETS geohash-nmmmnu
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

add_executable(main main.cc)
target_link_libraries(main geohash-nmmmnu)

add_test(NAME main COMMAND main)

install(FILES geohash.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} RENAME geohash-nmmmnu.h)

set(PC_CONTENT "prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: ${PROJECT_NAME}
Description: ${PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -l${PROJECT_NAME}
Cflags: -I\${includedir}
")
file(WRITE ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.pc "${PC_CONTENT}")
install(FILES ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.pc DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
