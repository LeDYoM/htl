module;

#include <cstdlib>

#ifdef NDEBUG
    #undef CHECK_LEAKS_MSVC
#else
    #define CHECK_LEAKS_MSVC
#endif

#ifdef CHECK_LEAKS_MSVC
    #define _CRTDBG_MAP_ALLOC
    #include <stdlib.h>
    #include <crtdbg.h>
    #include <source_location>
#endif

export module htypes:allocator_malloc_free;

import :allocatorfunc;

void htl_free_with_size(void* block, std::size_t const)
{
#ifdef CHECK_LEAKS_MSVC
    _free_dbg(block, _CLIENT_BLOCK);
#else
    free(block);
#endif
}

void* htl_malloc(std::size_t const size)
{
#ifdef CHECK_LEAKS_MSVC
    std::source_location const sl = std::source_location::current();

    return _malloc_dbg(size, _CLIENT_BLOCK, sl.file_name(),
                       static_cast<int>(sl.line()));
#else
    return malloc(size);
#endif
}

namespace htps
{
export template <typename T>
using AllocatorMallocFree = AllocatorFunc<T, htl_malloc, htl_free_with_size>;
}  // namespace htps
