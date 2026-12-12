set(DATA ${CMAKE_CURRENT_SOURCE_DIR}/data)

# Every tests/data/*.xml becomes a test: readg3iter must exit with 0.
# If tests/data/<name>.expected exists, the program output is also
# compared with it.
file(GLOB INPUTS CONFIGURE_DEPENDS ${DATA}/*.xml)

foreach(f IN LISTS INPUTS)
    get_filename_component(name ${f} NAME_WE)

    add_test(NAME read_${name} COMMAND readg3iter ${f})

    if(EXISTS ${DATA}/${name}.expected)
        add_test(NAME cmp_${name}
                 COMMAND ${CMAKE_COMMAND}
                         -DPROG=$<TARGET_FILE:readg3iter>
                         -DINPUT=${f}
                         -DEXPECTED=${DATA}/${name}.expected
                         -DOUTPUT=${CMAKE_CURRENT_BINARY_DIR}/${name}.out
                         -P ${CMAKE_CURRENT_SOURCE_DIR}/compare.cmake)
    endif()
endforeach()

# Inputs that are supposed to make readg3iter fail, e.g.:
# set_tests_properties(read_broken PROPERTIES WILL_FAIL TRUE)
