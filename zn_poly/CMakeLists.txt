cmake_minimum_required(VERSION 3.16)
project(zn_poly VERSION 0.9 LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

find_path(GMP_INCLUDE_DIR NAMES gmp.h REQUIRED)
find_library(GMP_LIBRARY NAMES gmp REQUIRED)

set(ZN_POLY_LIB_SOURCES
	src/array.c
	src/invert.c
	src/ks_support.c
	src/mulmid.c
	src/mulmid_ks.c
	src/misc.c
	src/mpn_mulmid.c
	src/mul.c
	src/mul_fft.c
	src/mul_fft_dft.c
	src/mul_ks.c
	src/nuss.c
	src/pack.c
	src/pmf.c
	src/pmfvec_fft.c
	src/tuning.c
	src/zn_mod.c
)

add_library(zn_poly SHARED ${ZN_POLY_LIB_SOURCES})
target_include_directories(zn_poly
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
		$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/zn_poly>
	PRIVATE
		${GMP_INCLUDE_DIR}
)
target_compile_definitions(zn_poly PRIVATE NDEBUG)
target_link_libraries(zn_poly PRIVATE ${GMP_LIBRARY})
set_target_properties(zn_poly PROPERTIES
	OUTPUT_NAME "zn_poly"
	SOVERSION "0.9"
)

install(TARGETS zn_poly
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES include/zn_poly.h include/wide_arith.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/zn_poly
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/zn_poly.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: zn_poly
Description: Library for polynomial arithmetic
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lzn_poly
Cflags: -I\${includedir}/zn_poly
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/zn_poly.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

if(BUILD_TESTING)
	add_executable(zn_poly_test
		${ZN_POLY_LIB_SOURCES}
		test/test.c
		test/ref_mul.c
		test/invert-test.c
		test/pmfvec_fft-test.c
		test/mulmid_ks-test.c
		test/mpn_mulmid-test.c
		test/mul_fft-test.c
		test/mul_ks-test.c
		test/nuss-test.c
		test/pack-test.c
		test/support.c
	)
	target_include_directories(zn_poly_test PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/include
		${GMP_INCLUDE_DIR}
	)
	target_compile_definitions(zn_poly_test PRIVATE DEBUG)
	target_link_libraries(zn_poly_test PRIVATE ${GMP_LIBRARY} m)
	add_test(NAME zn_poly_test COMMAND zn_poly_test -quick all)
endif()
