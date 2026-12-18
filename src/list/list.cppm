export module htypes:list;

import :allocator;
import :basic_list;

namespace htps
{
export template <typename T, typename Allocator = AllocatorType<T>>
using list = basic_list<T, Allocator>;

}  // namespace htps
