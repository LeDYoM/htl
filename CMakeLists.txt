set(CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/../cmake_modules" ${CMAKE_MODULE_PATH})

cmake_minimum_required(VERSION 3.14)
project("HTL"
  VERSION 0.9.2.2
  DESCRIPTION "Hyper Template Library"
  HOMEPAGE_URL https://github.com/LeDYoM/htl
  LANGUAGES CXX
)

# Start common part to get CMake common scripts
include(FetchContent)

# Fetch my cmake utils package
FetchContent_Declare(
  cmake_ledyom_utils
  GIT_REPOSITORY https://github.com/LeDYoM/cmake_ledyom_utils.git
)

FetchContent_MakeAvailable(cmake_ledyom_utils)
list(APPEND CMAKE_MODULE_PATH ${cmake_ledyom_utils_SOURCE_DIR})

include(c_l_u_a)

set(target htl)
add_library(${target} OBJECT)

# Memory management
set(allocator_file src/memory/allocator_malloc_free.cppm)
if(MSVC)
  set(allocator_file src/memory/allocator_malloc_free_msvc.cppm)
endif()

message("Allocator file: ${allocator_file}")
target_sources(${target} PRIVATE FILE_SET CXX_MODULES
  FILES
  ${allocator_file}
  src/memory/allocator_type.cppm
  src/memory/allocatorfunc.cppm
  src/memory/basic_construct_destruct.cppm
)

target_sources(${target} PRIVATE FILE_SET CXX_MODULES
  FILES
  src/list/basic_list_const_iterator.cppm
  src/list/basic_list_intrusive.cppm
  src/list/basic_list_iterator.cppm
  src/list/basic_list.cppm
  src/list/doubly_linked_node.cppm
  src/list/list_intrusive.cppm
  src/list/list.cppm
  src/smart_pointers/counter.cppm
  src/smart_pointers/managed_pointer.cppm
  src/smart_pointers/shared_ptr.cppm
  src/smart_pointers/unique_ptr.cppm
  src/smart_pointers/weak_ptr.cppm
  src/vector/growpolicy.cppm
  src/vector/vector_base.cppm
  src/vector/vector_stack_base.cppm
  src/vector/vector_stack.cppm
  src/vector/vector_storage.cppm
  src/vector/vector.cppm
  src/array.cppm
  src/algos.cppm
  src/basic_dictionary.cppm
  src/basic_str.cppm
  src/basic_types.cppm
  src/cast.cppm
  src/dictionary.cppm
  src/function.cppm
  src/hash_table.cppm
  src/hash.cppm
  src/htypes.cppm
  src/lockable_vector.cppm
  src/menum.cppm
  src/p_impl_pointer.cppm
  src/pair.cppm
  src/raw_memory.cppm
  src/span.cppm
  src/stack.cppm
  src/str_functions.cppm
  src/str_literal.cppm
  src/str_view.cppm
  src/str.cppm
)

if(MSVC)
  target_compile_options(${target} INTERFACE
    "/wd4514;"  # Unused functions
    "/wd4625;"  # Copy constructor implicitly generated
    "/wd4626;"  # Copy assignment implicitly generated
    "/wd5045;"  # Compiler will insert Spectre mitigation for memory load
    "/wd4820;"  # Padding bytes
    )

  target_compile_options(${target} PRIVATE
    "/wd5045;"  # Compiler will insert Spectre mitigation for memory load
    "/wd4820;"  # Padding bytes
    "/wd4514;"  # Unused functions
    )
endif()

target_include_directories(${target} PUBLIC src)
set_my_standards_cxx_options(${target} 23)
add_subdirectory(tests)

message(STATUS "Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "Compiler ID: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Compiler frontend variant: ${CMAKE_CXX_COMPILER_FRONTEND_VARIANT}")
message(STATUS "Compiler version: ${CMAKE_CXX_COMPILER_VERSION}")
