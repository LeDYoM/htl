export module htypes:list_intrusive;

import :allocator;
import :basic_list_intrusive;

namespace htps
{
export template <typename T, typename Allocator = AllocatorType<T>>
    requires doubly_linked_node<T>
using list_intrusive = basic_list_intrusive<T, Allocator>;

}  // namespace htps
