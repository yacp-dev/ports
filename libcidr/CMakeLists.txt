cmake_minimum_required(VERSION 3.5...3.30)
project(libcidr VERSION 1.2.3 LANGUAGES C)

include(GNUInstallDirs)

add_library(cidr SHARED
	src/cidr_addr.c
	src/cidr_compare.c
	src/cidr_from_str.c
	src/cidr_get.c
	src/cidr_inaddr.c
	src/cidr_mem.c
	src/cidr_misc.c
	src/cidr_net.c
	src/cidr_num.c
	src/cidr_to_str.c
)
target_include_directories(cidr
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
		$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
	PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/src/include
)
target_compile_definitions(cidr PRIVATE _XOPEN_SOURCE=600)
set_target_properties(cidr PROPERTIES
	C_STANDARD 99
	C_STANDARD_REQUIRED ON
	OUTPUT_NAME cidr
	SOVERSION 0
	VERSION ${PROJECT_VERSION}
)

add_executable(cidrcalc src/examples/cidrcalc/cidrcalc.c)
target_link_libraries(cidrcalc PRIVATE cidr)
target_compile_definitions(cidrcalc PRIVATE _XOPEN_SOURCE=600)
set_target_properties(cidrcalc PROPERTIES
	C_STANDARD 99
	C_STANDARD_REQUIRED ON
)

install(TARGETS cidr
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(TARGETS cidrcalc
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(FILES include/libcidr.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

set(CIDR_DOCDIR "${CMAKE_INSTALL_FULL_DOCDIR}/reference")
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/docs/libcidr.3.in" _man_in)
string(REPLACE "%%DOCDIR%%" "${CIDR_DOCDIR}" _man_out "${_man_in}")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libcidr.3" "${_man_out}")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libcidr.3"
	DESTINATION ${CMAKE_INSTALL_MANDIR}/man3
)

file(GLOB CIDR_REF_DOCS
	"${CMAKE_CURRENT_SOURCE_DIR}/docs/reference/libcidr*"
	"${CMAKE_CURRENT_SOURCE_DIR}/docs/reference/codelibrary-html.css"
)
install(FILES ${CIDR_REF_DOCS}
	DESTINATION ${CMAKE_INSTALL_DOCDIR}/reference
)
install(FILES src/examples/README
	DESTINATION ${CMAKE_INSTALL_DOCDIR}/examples
)
install(FILES src/examples/cidrcalc/cidrcalc.c
	DESTINATION ${CMAKE_INSTALL_DOCDIR}/examples/cidrcalc
)
install(FILES
	src/examples/acl/acl.c
	src/examples/acl/acl.example
	DESTINATION ${CMAKE_INSTALL_DOCDIR}/examples/acl
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libcidr.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libcidr
Description: Library to handle manipulating CIDR netblocks in IPv4 and IPv6
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lcidr
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libcidr.pc"
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

include(CTest)
if(BUILD_TESTING)
	find_package(Perl)
	if(PERL_FOUND)
		add_executable(cidr_mkstr src/test/mkstr/mkstr.c)
		target_link_libraries(cidr_mkstr PRIVATE cidr)
		target_compile_definitions(cidr_mkstr PRIVATE _XOPEN_SOURCE=600)
		set_target_properties(cidr_mkstr PROPERTIES
			C_STANDARD 99
			C_STANDARD_REQUIRED ON
		)
		add_test(
			NAME mkstr_regression
			COMMAND "${PERL_EXECUTABLE}" -e [===[
use strict;
use warnings;
my ($exe, $arr) = @ARGV;
our %TESTS;
require $arr;
my ($p, $f) = (0, 0);
for my $inp (keys %{$TESTS{mkstr}}) {
	for my $att (@{$TESTS{mkstr}{$inp}}) {
		my @args = ('-_', split(' ', $att->{args} // ''), $inp);
		open(my $fh, '-|', $exe, @args) or die $!;
		my $ret = <$fh> // '';
		close($fh);
		chomp $ret;
		my ($outp) = ($ret =~ /^'(.*)' -> '(.*)'$/) ? $2 : '';
		if ($outp ne $att->{res}) {
			print "FAIL $inp (@args): got '$outp', expected '$att->{res}'\n";
			$f++;
		} else {
			$p++;
		}
	}
}
print "$p pass, $f fail\n";
exit($f > 0 ? 1 : 0);
]===]
				"$<TARGET_FILE:cidr_mkstr>"
				"${CMAKE_CURRENT_SOURCE_DIR}/src/test/regression/arr.pl"
		)
	endif()
endif()
