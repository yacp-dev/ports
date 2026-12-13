cmake_minimum_required(VERSION 3.16)
project(wolfpsa VERSION 5.9.4 LANGUAGES C)

include(GNUInstallDirs)

if(NOT DEFINED WOLFSSL_PATH)
    set(WOLFSSL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../wolfssl-${PROJECT_VERSION}-stable")
endif()
get_filename_component(WOLFSSL_PATH "${WOLFSSL_PATH}" ABSOLUTE)

if(NOT EXISTS "${WOLFSSL_PATH}/wolfcrypt/src/aes.c")
    message(FATAL_ERROR "wolfSSL sources not found at WOLFSSL_PATH=${WOLFSSL_PATH}")
endif()

file(GLOB WOLFPSA_SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

set(WOLFCRYPT_SRC
    "${WOLFSSL_PATH}/wolfcrypt/src/aes.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/ascon.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/asn.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/chacha.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/chacha20_poly1305.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/cmac.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/coding.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/cpuid.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/cryptocb.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/curve25519.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/curve448.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/des3.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/dsa.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/ecc.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/ecc_fp.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/ed25519.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/ed448.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/error.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/fe_operations.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/ge_operations.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/fe_448.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/ge_448.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/hash.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/hmac.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/integer.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/kdf.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/logging.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/md5.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/memory.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/poly1305.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/pwdbased.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/random.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/ripemd.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/rsa.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/sha.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/sha256.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/sha3.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/sha512.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/signature.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/sp_c32.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/sp_c64.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/sp_int.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/sp_x86_64.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/tfm.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/wc_encrypt.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/wc_lms.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/wc_lms_impl.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/wc_mldsa.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/wc_mlkem.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/wc_mlkem_poly.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/wc_port.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/wc_xmss.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/wc_xmss_impl.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/wolfentropy.c"
    "${WOLFSSL_PATH}/wolfcrypt/src/wolfmath.c"
)

add_library(wolfpsa SHARED ${WOLFPSA_SRC} ${WOLFCRYPT_SRC})

set_target_properties(wolfpsa PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 0
)

target_compile_definitions(wolfpsa PRIVATE WOLFSSL_USER_SETTINGS)

target_include_directories(wolfpsa PRIVATE
    "${WOLFSSL_PATH}"
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/wolfpsa"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# Generate Windows/Cygwin .def export file from wolfpsa.map so internal wolfCrypt
# symbols are not re-exported and cannot collide with libwolfssl.
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/wolfpsa.map" _wolfpsa_map)
string(REGEX REPLACE "/\\*([^*]|\\*[^/])*\\*/" "" _wolfpsa_map "${_wolfpsa_map}")
string(REGEX REPLACE ".*global:[ \t\r\n]*(.*)local:.*" "\\1" _wolfpsa_globals "${_wolfpsa_map}")
string(REGEX MATCHALL "[A-Za-z0-9_]+" _wolfpsa_syms "${_wolfpsa_globals}")
set(_wolfpsa_def "EXPORTS\n")
foreach(_sym IN LISTS _wolfpsa_syms)
    string(APPEND _wolfpsa_def "    ${_sym}\n")
endforeach()
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/wolfpsa.def" "${_wolfpsa_def}")

if(CYGWIN OR WIN32)
    target_sources(wolfpsa PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/wolfpsa.def")
endif()

install(TARGETS wolfpsa
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/wolfpsa/"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/wolfpsa"
    FILES_MATCHING PATTERN "*.h"
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/wolfpsa.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: wolfpsa
Description: PSA Crypto API engine backed by wolfCrypt
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lwolfpsa
Cflags: -I\${includedir}/wolfpsa
")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/wolfpsa.pc"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
