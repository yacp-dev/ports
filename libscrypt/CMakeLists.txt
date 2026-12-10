cmake_minimum_required(VERSION 3.17)

project(libscrypt VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)

# upstream's libscrypt.version, plus the two functions main.c calls
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libscrypt.version"
"libscrypt {
	global: libscrypt_check;
libscrypt_hash;
libscrypt_mcf;
libscrypt_salt_gen;
libscrypt_scrypt;
libscrypt_hexconvert;
libscrypt_b64_encode;
	local: *;
};
")

add_library(scrypt SHARED
    crypto_scrypt-nosse.c
    sha256.c
    crypto_scrypt-hexconvert.c
    crypto-mcf.c
    b64.c
    crypto-scrypt-saltgen.c
    crypto_scrypt-check.c
    crypto_scrypt-hash.c
    slowequals.c)
set_target_properties(scrypt PROPERTIES
    SOVERSION 0
    PUBLIC_HEADER libscrypt.h)
target_compile_definitions(scrypt PRIVATE _FORTIFY_SOURCE=2)
target_compile_options(scrypt PRIVATE -Wall -fstack-protector)
target_link_options(scrypt PRIVATE
    "-Wl,--version-script=${CMAKE_CURRENT_BINARY_DIR}/libscrypt.version")
target_link_libraries(scrypt PRIVATE m)

install(TARGETS scrypt
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libscrypt.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libscrypt
Description: Replacement for bcrypt
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lscrypt
Cflags: -I\${includedir} -fstack-protector
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libscrypt.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

enable_testing()
add_executable(reference main.c)
target_link_libraries(reference PRIVATE scrypt)
add_test(NAME reference COMMAND reference)
