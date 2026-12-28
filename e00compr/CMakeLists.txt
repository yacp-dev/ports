cmake_minimum_required(VERSION 3.16)
project(e00compr VERSION 1.0.1 LANGUAGES C)

include(GNUInstallDirs)

add_library(e00compr SHARED
	e00read.c
	e00write.c
	cpl_error.c
	cpl_conv.c
	cpl_vsisimple.c
)
set_target_properties(e00compr PROPERTIES
	VERSION ${PROJECT_VERSION}
	SOVERSION 1
)

add_executable(e00conv e00conv.c)
target_link_libraries(e00conv PRIVATE e00compr)

install(TARGETS e00compr
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(TARGETS e00conv
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(FILES
	e00compr.h
	cpl_port.h
	cpl_conv.h
	cpl_error.h
	cpl_vsi.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/e00compr
)
install(FILES e00conv.1
	DESTINATION ${CMAKE_INSTALL_MANDIR}/man1
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/e00compr.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: e00compr
Description: Library to Read/Write Compressed E00 Files
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -le00compr
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/e00compr.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

include(CTest)
if(BUILD_TESTING)
	set(_test_dir "${CMAKE_CURRENT_BINARY_DIR}/ctest")
	file(MAKE_DIRECTORY "${_test_dir}")
	file(WRITE "${_test_dir}/input.e00"
"EXP  0
GRD  2
         2         2  1 0.10000000000000E+01
 0.10000000000000E+01 0.10000000000000E+01
 0.00000000000000E+00 0.00000000000000E+00
-0.34028234663853E+39
 0.10000000000000E+01 0.20000000000000E+01
 0.30000000000000E+01 0.40000000000000E+01
EOS
")
	file(WRITE "${_test_dir}/run_roundtrip.cmake"
"execute_process(
	COMMAND \"\${E00CONV}\" \"\${DIR}/input.e00\" \"\${DIR}/baseline_\${LEVEL}.e00\" NONE
	RESULT_VARIABLE rc
)
if(NOT rc EQUAL 0)
	message(FATAL_ERROR \"e00conv baseline (\${LEVEL}) failed with \${rc}\")
endif()
execute_process(
	COMMAND \"\${E00CONV}\" \"\${DIR}/baseline_\${LEVEL}.e00\" \"\${DIR}/compressed_\${LEVEL}.e00\" \"\${LEVEL}\"
	RESULT_VARIABLE rc
)
if(NOT rc EQUAL 0)
	message(FATAL_ERROR \"e00conv compress (\${LEVEL}) failed with \${rc}\")
endif()
execute_process(
	COMMAND \"\${E00CONV}\" \"\${DIR}/compressed_\${LEVEL}.e00\" \"\${DIR}/restored_\${LEVEL}.e00\" NONE
	RESULT_VARIABLE rc
)
if(NOT rc EQUAL 0)
	message(FATAL_ERROR \"e00conv decompress (\${LEVEL}) failed with \${rc}\")
endif()
execute_process(
	COMMAND \"\${CMAKE_COMMAND}\" -E compare_files \"\${DIR}/baseline_\${LEVEL}.e00\" \"\${DIR}/restored_\${LEVEL}.e00\"
	RESULT_VARIABLE rc
)
if(NOT rc EQUAL 0)
	message(FATAL_ERROR \"roundtrip mismatch for \${LEVEL}\")
endif()
")

	add_test(
		NAME e00conv_partial_roundtrip
		COMMAND "${CMAKE_COMMAND}"
			"-DE00CONV=$<TARGET_FILE:e00conv>"
			"-DDIR=${_test_dir}"
			"-DLEVEL=PARTIAL"
			-P "${_test_dir}/run_roundtrip.cmake"
	)
	add_test(
		NAME e00conv_full_roundtrip
		COMMAND "${CMAKE_COMMAND}"
			"-DE00CONV=$<TARGET_FILE:e00conv>"
			"-DDIR=${_test_dir}"
			"-DLEVEL=FULL"
			-P "${_test_dir}/run_roundtrip.cmake"
	)
endif()
