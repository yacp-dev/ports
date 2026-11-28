cmake_minimum_required(VERSION 3.28)
project(equihash
  VERSION 1.0.10
  DESCRIPTION "Memory-hard PoW with fast verification"
  HOMEPAGE_URL "https://github.com/stef/equihash")

include(GNUInstallDirs)
include(CTest)

find_package(pkgconfig)
pkg_check_modules(SODIUM REQUIRED libsodium)

add_library(equihash SHARED equihash.cc)
target_link_libraries(equihash PRIVATE ${SODIUM_LIBRARIES})
set_target_properties(equihash PROPERTIES SOVERSION 0)

install(TARGETS equihash
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

add_executable(main main.c bench.cc)
target_link_libraries(main PRIVATE equihash)
set_target_properties(main PROPERTIES OUTPUT_NAME equihash)
install(TARGETS main RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(FILES equihash.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

add_test(NAME bench COMMAND equihash bench)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/equihash.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: equihash
Description: ${CMAKE_PROJECT_DESCRIPTION}
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lequihash
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/equihash.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
