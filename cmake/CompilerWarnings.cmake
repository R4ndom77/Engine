# engine_set_warnings(<target>)
# Applies the project's warning flags to a target. INTERFACE targets get them
# as INTERFACE options so they apply to whatever consumes the headers.
function(engine_set_warnings target)
    if(MSVC)
        set(warnings /W4 /permissive-)
    else()
        set(warnings -Wall -Wextra -Wpedantic -Wshadow -Wconversion
                     -Wsign-conversion -Wnon-virtual-dtor -Wold-style-cast)
    endif()

    get_target_property(type ${target} TYPE)
    if(type STREQUAL "INTERFACE_LIBRARY")
        target_compile_options(${target} INTERFACE ${warnings})
    else()
        target_compile_options(${target} PRIVATE ${warnings})
    endif()
endfunction()
