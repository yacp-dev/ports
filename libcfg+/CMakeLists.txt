cmake_minimum_required(VERSION 3.16)
project(libcfg+ VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)
include(CheckIncludeFile)

check_include_file("ctype.h" HAVE_CTYPE_H)
check_include_file("errno.h" HAVE_ERRNO_H)
check_include_file("float.h" HAVE_FLOAT_H)
check_include_file("limits.h" HAVE_LIMITS_H)
check_include_file("math.h" HAVE_MATH_H)
check_include_file("memory.h" HAVE_MEMORY_H)
check_include_file("stdarg.h" HAVE_STDARG_H)
check_include_file("stdio.h" HAVE_STDIO_H)
check_include_file("stdlib.h" HAVE_STDLIB_H)
check_include_file("string.h" HAVE_STRING_H)
check_include_file("strings.h" HAVE_STRINGS_H)
check_include_file("unistd.h" HAVE_UNISTD_H)

set(_config_h "#ifndef _CONFIG_H\n#define _CONFIG_H\n#define STDC_HEADERS 1\n")
foreach(_hdr IN ITEMS
    HAVE_CTYPE_H HAVE_ERRNO_H HAVE_FLOAT_H HAVE_LIMITS_H HAVE_MATH_H
    HAVE_MEMORY_H HAVE_STDARG_H HAVE_STDIO_H HAVE_STDLIB_H HAVE_STRING_H
    HAVE_STRINGS_H HAVE_UNISTD_H)
    if(${_hdr})
        string(APPEND _config_h "#define ${_hdr} 1\n")
    endif()
endforeach()
string(APPEND _config_h "
#ifndef PLATON_FUNC
# define PLATON_FUNC(_name) cfg_ ## _name
#endif
#ifndef _PLATON_FUNC_STR
# define _PLATON_FUNC_STR(_name) #_name
#endif
#ifndef PLATON_FUNC_STR
# define PLATON_FUNC_STR(_name) _PLATON_FUNC_STR(cfg_ ## _name)
#endif
#endif\n")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/config.h" "${_config_h}")

add_library(cfg+ SHARED
    src/cfg+.c
    src/parse.c
    src/props.c
    src/cmdline.c
    src/cfgfile.c
    src/shared.c
    src/platon/str/strplus.c
    src/platon/str/strctype.c
    src/platon/str/strdyn.c
    src/platon/str/dynfgets.c
)
target_compile_definitions(cfg+ PRIVATE HAVE_CONFIG_H=1)
target_include_directories(cfg+ PRIVATE
    "${CMAKE_CURRENT_BINARY_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)
set_target_properties(cfg+ PROPERTIES
    OUTPUT_NAME "cfg+"
    SOVERSION 0
    C_STANDARD 17
)

install(TARGETS cfg+
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)

install(FILES src/cfg+.h
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/platon"
)
install(CODE "
    set(_inc \"\$ENV{DESTDIR}\${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_INCLUDEDIR}\")
    file(CREATE_LINK \"platon/cfg+.h\" \"\${_inc}/cfg+.h\" SYMBOLIC)
    file(CREATE_LINK \"cfg+.h\" \"\${_inc}/platon/cfg.h\" SYMBOLIC)
    file(CREATE_LINK \"platon/cfg.h\" \"\${_inc}/cfg.h\" SYMBOLIC)
")

file(GLOB _manpages "${CMAKE_CURRENT_SOURCE_DIR}/doc/man/*.3.gz")
install(FILES ${_manpages} DESTINATION "${CMAKE_INSTALL_MANDIR}/man3")

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libcfg+.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libcfg+
Description: Command line and configuration file parsing library
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lcfg+
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libcfg+.pc"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/pkgconfig"
)
