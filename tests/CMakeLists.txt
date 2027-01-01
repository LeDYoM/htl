cmake_minimum_required (VERSION 3.14)
project(htl_utests CXX)

testing_init()

set(target ${PROJECT_NAME})

set(SOURCE_TESTS
#    algos
#    array
#    basic_dictionary
#    dictionary
#    function
#    hash
    list_intrusive
#    list
#    lockable_vector
#    menum
#    pair
#    shared_ptr
#    span
#    stack
#    str_functions
#    str_literal
#    str_view
#    str
#    unique_ptr
#    vector_stack
#    vector
#    weak_ptr
)

add_test_executable(${target} SOURCE_TESTS ${SOURCE_TESTS})
target_sources(${target} PRIVATE mem_leak_msvc_crt_.cpp)
target_link_libraries(${target} PRIVATE htl)

if(MSVC)
  target_compile_options(${target} PRIVATE
    "/wd4324;" # structure was padded due to alignment specifier
    "/wd4868;"
   )
endif()
