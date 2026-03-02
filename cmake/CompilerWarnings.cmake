function(set_project_warnings target_name)
    set(MSVC_WARNINGS /W4 /w14640 /permissive-)
    set(GCC_WARNINGS
        -Wall -Wextra -Wpedantic
        -Wshadow -Wnon-virtual-dtor
        -Wold-style-cast -Wcast-align
        -Wunused -Woverloaded-virtual
        -Wconversion -Wsign-conversion
        -Wnull-dereference -Wdouble-promotion
        -Wformat=2 -Wimplicit-fallthrough
    )
    set(CLANG_WARNINGS ${GCC_WARNINGS} -Wno-unknown-warning-option)

    if(MSVC)
        set(WARNINGS ${MSVC_WARNINGS})
    elseif(CMAKE_CXX_COMPILER_ID MATCHES ".*Clang")
        set(WARNINGS ${CLANG_WARNINGS})
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        set(WARNINGS ${GCC_WARNINGS})
    else()
        message(WARNING "Unknown compiler '${CMAKE_CXX_COMPILER_ID}', no warnings set")
    endif()

    target_compile_options(${target_name} PRIVATE ${WARNINGS})
endfunction()
