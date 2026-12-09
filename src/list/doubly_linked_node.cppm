module;

#include <concepts>

export module htypes:doubly_linked_node;

namespace htps
{
template <class T>
concept doubly_linked_node = requires {
    requires std::same_as<decltype(&T::prev), T * T::*>;
    requires std::same_as<decltype(&T::next), T * T::*>;
};
}  // namespace htps
