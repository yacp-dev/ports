cmake_minimum_required(VERSION 3.16)
project(libCello VERSION ${VERSION} LANGUAGES C)

include(GNUInstallDirs)
include(CTest)

add_library(Cello SHARED
    src/Alloc.c
    src/Array.c
    src/Assign.c
    src/Cmp.c
    src/Concat.c
    src/Doc.c
    src/Exception.c
    src/File.c
    src/Function.c
    src/GC.c
    src/Get.c
    src/Hash.c
    src/Iter.c
    src/Len.c
    src/List.c
    src/Num.c
    src/Pointer.c
    src/Push.c
    src/Resize.c
    src/Show.c
    src/Start.c
    src/String.c
    src/Table.c
    src/Thread.c
    src/Tree.c
    src/Tuple.c
    src/Type.c
)
target_include_directories(Cello PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(Cello PRIVATE m pthread)
set_target_properties(Cello PROPERTIES
    SOVERSION 0
    C_STANDARD 99
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS ON
)

install(TARGETS Cello
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES include/Cello.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/libCello.pc"
"prefix=${CMAKE_INSTALL_PREFIX}
exec_prefix=\${prefix}
libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}
includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}

Name: libCello
Description: High Level C
Version: ${PROJECT_VERSION}
Libs: -L\${libdir} -lCello
Cflags: -I\${includedir}
")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libCello.pc"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

if(BUILD_TESTING)
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/tests")
    add_executable(Cello_test tests/test.c tests/ptest.c)
    target_include_directories(Cello_test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/tests)
    target_link_libraries(Cello_test PRIVATE Cello)
    set_target_properties(Cello_test PROPERTIES
        C_STANDARD 99
        C_STANDARD_REQUIRED ON
        C_EXTENSIONS ON
    )
    add_test(NAME Cello_test COMMAND Cello_test)
endif()
