cmake_minimum_required(VERSION 3.5...3.30)
project(siplog LANGUAGES C)

include(GNUInstallDirs)
find_package(Threads REQUIRED)

add_compile_definitions(_GNU_SOURCE)

add_library(siplog SHARED
	siplog.c
	siplog_logfile_async.c
)
target_include_directories(siplog PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(siplog PRIVATE Threads::Threads)
set_target_properties(siplog PROPERTIES
	OUTPUT_NAME siplog
	SOVERSION 0
	VERSION ${VERSION}
)

install(TARGETS siplog
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES siplog.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/siplog.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: siplog
Description: Multi-threaded library for low-latency/high-volume SIP logging
Version: ${VERSION}
Libs: -L\${libdir} -lsiplog
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/siplog.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

enable_testing()
add_executable(siplog-test test.c siplog_mem_debug.c)
target_include_directories(siplog-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(siplog-test PRIVATE -include siplog_mem_debug.h)
target_link_libraries(siplog-test PRIVATE siplog Threads::Threads)
add_test(NAME siplog-test COMMAND siplog-test)
