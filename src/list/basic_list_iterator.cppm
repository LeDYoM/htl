export module htypes:basic_list_iterator;

import :btypes;

namespace htps
{
export template <typename T>
class basic_list_iterator final
{
    T* m_pointer{nullptr};

public:
    using reference       = T&;        //< Reference to member
    using const_reference = const T&;  //< Const reference to members
    using pointer         = T*;        //< Pointer to the contained data type
    using const_pointer =
        T const*;  //< Pointer to const to the contained data type

    constexpr basic_list_iterator() noexcept = default;

    explicit constexpr basic_list_iterator(T* element) noexcept :
        m_pointer{element}
    {}

    constexpr pointer operator->() noexcept { return m_pointer; }
    constexpr const_pointer operator->() const noexcept { return m_pointer; }

    constexpr pointer get() noexcept { return m_pointer; }
    constexpr const_pointer get() const noexcept { return m_pointer; }

    constexpr reference operator*() noexcept { return *m_pointer; }
    constexpr const_reference operator*() const noexcept { return *m_pointer; }

    // Prefix increment
    basic_list_iterator& operator++()
    {
        m_pointer = m_pointer->next;
        return *this;
    }

    // Postfix increment
    basic_list_iterator operator++(int)
    {
        basic_list_iterator tmp{*this};
        m_pointer = m_pointer->next;
        return tmp;
    }

    // Prefix decrement
    basic_list_iterator& operator--()
    {
        m_pointer = m_pointer->prev;
        return *this;
    }

    // Postfix decrement
    basic_list_iterator operator--(int)
    {
        basic_list_iterator tmp{*this};
        (void)(--(*this));
        return tmp;
    }

    bool operator==(basic_list_iterator const& rhs) const noexcept = default;

    bool operator==(nullptr_t) const noexcept { return m_pointer == nullptr; }
};
}  // namespace htps
