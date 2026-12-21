export module htypes:list;

import :allocator;
import :basic_list;

namespace htps
{
export template <typename T,
                 template <typename> typename Allocator = AllocatorType>
using list = basic_list<T, Allocator>;

}  // namespace htps
