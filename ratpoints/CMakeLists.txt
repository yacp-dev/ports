# Equivalent of upstream's Makefile (all, install and "make test").
cmake_minimum_required(VERSION 3.20)

file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/Makefile" _version REGEX "^VERSION *=")
string(REGEX REPLACE "^VERSION *= *" "" _version "${_version}")
project(ratpoints VERSION "${_version}" LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

# CCFLAGS0 and CCFLAGS1.  The Makefile defaults to AVX2 (CCFLAGS256) and says
# to change it to match the processor; CCFLAGS128 runs on every x86-64 CPU.
set(PRIME_SIZE 8)
add_compile_options(-Wall -fomit-frame-pointer -pthread)
add_compile_definitions(RATPOINTS_MAX_BITS_IN_PRIME=${PRIME_SIZE} USE_AVX128)
add_link_options(-pthread)

set_source_files_properties(sift.c PROPERTIES COMPILE_OPTIONS "-funroll-loops")
set_source_files_properties(init.c bench_init.c
  PROPERTIES COMPILE_OPTIONS "-funroll-loops;-O3")

foreach(_header init_sieve find_points)
  add_executable(gen_${_header}_h gen_${_header}_h.c)
  target_link_libraries(gen_${_header}_h PRIVATE gmp m)
  add_custom_command(
    OUTPUT ${_header}.h
    COMMAND gen_${_header}_h > ${_header}.h
    DEPENDS gen_${_header}_h
    VERBATIM)
endforeach()
add_custom_target(generated_headers
  DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/init_sieve.h"
          "${CMAKE_CURRENT_BINARY_DIR}/find_points.h")

function(add_ratpoints_library target type)
  add_library(${target} ${type} sift.c init.c sturm.c find_points.c)
  add_dependencies(${target} generated_headers)
  target_include_directories(${target}
    PRIVATE "${CMAKE_CURRENT_BINARY_DIR}"
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
  target_link_libraries(${target} PUBLIC gmp PRIVATE m)
endfunction()

# The Makefile builds a static library only.  Upstream sets no SOVERSION.
add_ratpoints_library(libratpoints SHARED)
set_target_properties(libratpoints PROPERTIES
  OUTPUT_NAME ratpoints VERSION 0 SOVERSION 0)

add_executable(ratpoints main.c)
target_link_libraries(ratpoints PRIVATE libratpoints m)

install(TARGETS ratpoints libratpoints
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES ratpoints.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/ratpoints.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: ratpoints
Description: Optimized quadratic sieve algorithm
Version: ${PROJECT_VERSION}
Requires: gmp
Libs: -L\${libdir} -lratpoints
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/ratpoints.pc"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

if(NOT BUILD_TESTING)
  return()
endif()

# The suites of "make test".
set(_src "${CMAKE_CURRENT_SOURCE_DIR}")

function(add_ratpoints_program target source)
  add_executable(${target} ${source})
  add_dependencies(${target} generated_headers)
  target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
  target_link_libraries(${target} PRIVATE libratpoints gmp m)
endfunction()

add_ratpoints_program(rptest rptest.c)
foreach(_data many degrees)
  add_ratpoints_program(rptest-${_data} rptest.c)
  target_compile_definitions(rptest-${_data}
    PRIVATE "RATPOINTS_TESTDATA=\"testdata-${_data}.h\"")
endforeach()
add_ratpoints_program(rpapi rpapi.c)
add_ratpoints_program(bench_init bench_init.c)

function(add_sh_test name script)
  add_test(NAME ${name} COMMAND sh -c "${script}" ${ARGN})
endfunction()

add_sh_test(test1 "\"$0\" > rptest.out && cmp '${_src}/testbase' rptest.out"
  $<TARGET_FILE:rptest>)
add_sh_test(test1once [[
"$0" -O > rptest-once.out && cmp "$1/testbase" rptest-once.out &&
"$0" -O -dl 2 -z > rptest-once2.out && ! grep -q changed rptest-once2.out &&
"$0" -O -dl 0 -du 1000000 -S 100 > rptest-once3.out &&
cmp "$1/testbase" rptest-once3.out
]] $<TARGET_FILE:rptest> "${_src}")
add_sh_test(test1many
  "\"$0\" > rptest-many.out && cmp '${_src}/testbase-many' rptest-many.out"
  $<TARGET_FILE:rptest-many>)
add_sh_test(testdegrees
  "\"$0\" > rptest-degrees.out && cmp '${_src}/testbase-degrees' rptest-degrees.out"
  $<TARGET_FILE:rptest-degrees>)
add_sh_test(test2 [[
"$0" '247747600 -985905640 567207969 2396040466 52485681 -470135160 82342800' \
  1000000 -n 30 -N 30 -p 30 -q > test2.out && cmp "$1/testbase2" test2.out
]] $<TARGET_FILE:ratpoints> "${_src}")
foreach(_n 3 4)
  add_sh_test(test${_n} [[
RP="$0" sh "$1/test$2.sh" > "test$2.out" 2>&1 && cmp "$1/testbase$2" "test$2.out"
]] $<TARGET_FILE:ratpoints> "${_src}" ${_n})
endforeach()
add_sh_test(testapi
  "\"$0\" > testapi.out 2>&1 && cmp '${_src}/testbase-api' testapi.out"
  $<TARGET_FILE:rpapi>)
add_test(NAME testinit COMMAND bench_init 1)
add_test(NAME timing COMMAND ratpoints "1 0 126 0 441" 400000 -q)

# testmaxdegree (maxdegree.sh): the refusals at the bound on the degree, in a
# build with RATPOINTS_MAX_DEGREE 100.
add_ratpoints_library(ratpoints-maxdegree STATIC)
add_executable(ratpoints-md main.c)
add_executable(rpapi-md rpapi.c)
foreach(_target ratpoints-maxdegree ratpoints-md rpapi-md)
  target_compile_definitions(${_target} PRIVATE RATPOINTS_MAX_DEGREE=100)
endforeach()
foreach(_target ratpoints-md rpapi-md)
  target_link_libraries(${_target} PRIVATE ratpoints-maxdegree gmp m)
endforeach()
add_sh_test(testmaxdegree [[
run() { "$@"; echo "exit $?"; }
s=1; i=1; while [ $i -lt 100 ]; do s="$s 0"; i=$((i+1)); done; s="$s 1"
run "$0" "$s" 10 -q > coeffs101.ref
run "$1" "$s" 10 -q > coeffs101.out
printf '\nToo many coefficients.\n\nexit 3\n' > coeffs102.ref
run "$1" "$s 1" 10 -q > coeffs102.out
printf '\nIncorrect coefficients (not integers separated by blanks).\n\nexit 11\n' > coeffs102x.ref
run "$1" "$s 1 x" 10 -q > coeffs102x.out
"$2" > rpapi-md.out 2>&1
cmp coeffs101.ref coeffs101.out && cmp coeffs102.ref coeffs102.out &&
cmp coeffs102x.ref coeffs102x.out && cmp "$3/testbase-api" rpapi-md.out
]] $<TARGET_FILE:ratpoints> $<TARGET_FILE:ratpoints-md> $<TARGET_FILE:rpapi-md> "${_src}")
