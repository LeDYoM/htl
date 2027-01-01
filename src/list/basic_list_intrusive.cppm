module;

#include <initializer_list>
#include <cassert>
#include <utility>

export module htypes:basic_list_intrusive;

import :btypes;
import :doubly_linked_node;
import :basic_list_iterator;
import :basic_list_const_iterator;

namespace htps
{
/**
 * @brief Class implementing a list of nodes.
 * This basic implementation is the intrusive version. It will serve a a base to
 * implement the non intrusive version.
 * @tparam T Type of the element of the list. It must contain the required
 * members.
 * @tparam Allocator Allocator policy class.
 */
export template <typename T, typename Allocator>
    requires doubly_linked_node<T>
class basic_list_intrusive final
{
    T* m_begin{nullptr};

public:
    using iterator = basic_list_iterator<T>;  //< Iterator for the values
    using const_iterator =
        basic_list_const_iterator<T>;  //< Iterator pointing to const
                                       // values
    using reference       = T&;        //< Reference to member
    using rv_reference    = T&&;       //< r-value reference to member
    using const_reference = const T&;  //< Const reference to members
    using value_type      = T;   //< Value type of the contained data member
    using pointer         = T*;  //< Pointer to the contained data type
    using const_pointer =
        T const*;  //< Pointer to const to the contained data type
    using size_type = size_type;

    /**
     * @brief Default constructor, the list will contain 0 elements and be
     * empty.
     */
    constexpr basic_list_intrusive() noexcept = default;

    explicit constexpr basic_list_intrusive(T const& data) :
        m_begin{Allocator::make_one(data)}
    {
        m_begin->next = nullptr;
        m_begin->prev = nullptr;
    }

    explicit constexpr basic_list_intrusive(T data) :
        m_begin{Allocator::make_one(move(data))}
    {
        m_begin->next = nullptr;
        m_begin->prev = nullptr;
    }

    /**
     * @brief Construct from a couple of iterators
     * @note: In this case, the value for prev and next will be overwritten
     * @param[in] begin First element of the pair of iterators
     * @param[in] end One past the last element of the pair of iterators
     */
    constexpr basic_list_intrusive(pointer begin, pointer end)
    {
        while (begin != end)
        {
            push_back(begin++);
        }
    }

    explicit constexpr basic_list_intrusive(std::initializer_list<T> ilist)
    {
        for (auto&& elem : ilist)
        {
            push_back(elem);
        }
    }

    constexpr basic_list_intrusive(basic_list_intrusive const& rhs)
    {
        *this = rhs;
    }

    constexpr basic_list_intrusive(basic_list_intrusive&& rhs) noexcept :
        m_begin{std::exchange(rhs.m_begin, nullptr)}
    {}

    constexpr bool operator==(basic_list_intrusive const& rhs) const noexcept
    {
        auto this_iterator{begin()};
        auto rhs_iterator{rhs.begin()};

        while (this_iterator != nullptr)
        {
            if (rhs_iterator == nullptr)
            {
                return false;
            }
            else
            {
                if (!(*this_iterator == *rhs_iterator))
                {
                    return false;
                }
            }
            ++this_iterator;
            ++rhs_iterator;
        }

        return rhs_iterator == nullptr;
    }

    constexpr basic_list_intrusive& operator=(basic_list_intrusive const& rhs)
    {
        clear();

        const_iterator rhs_iterator{rhs.begin()};

        while (rhs_iterator != nullptr)
        {
            push_back((*rhs_iterator++));
        }
        return *this;
    }

    constexpr void swap(basic_list_intrusive& rhs) noexcept
    {
        std::swap(m_begin, rhs.m_begin);
    }

    constexpr basic_list_intrusive& operator=(
        basic_list_intrusive&& rhs) noexcept
    {
        std::swap(m_begin, rhs.m_begin);
        return *this;
    }

    constexpr iterator insert(iterator it, T* p_element)
    {
        // Cover insert at the beginning and/or empty list
        if (it == nullptr)
        {
            push_front(p_element);
            return iterator{p_element};
        }
        // Cover insert at the end with at least one element
        else if (it->next == nullptr)
        {
            push_back(p_element);
            return iterator{p_element};
        }
        // Other cases: At least one element that is not the last, so at least
        // two elements
        else
        {
            p_element->next = it->next;
            p_element->prev = it.get();

            it->next->prev = p_element;
            it->next       = p_element;
            return iterator{p_element};
        }
    }

    /**
     * @brief Insert an element in the list.
     * Insert an element at a given position in the list.
     * @param it Position where to insert the new element. nullptr means at
     * front.
     * @param element rvalue of the element to insert.
     * @return iterator to the new inserted element.
     */
    constexpr iterator insert(iterator it, T&& element)
    {
        return insert(it, Allocator::make_one(move(element)));
    }

    constexpr iterator insert(iterator it, T const& element)
    {
        return insert(it, Allocator::make_one(element));
    }

    constexpr iterator begin() noexcept { return iterator{m_begin}; }

    constexpr const_iterator begin() const noexcept
    {
        return const_iterator{m_begin};
    }

    constexpr const_iterator cbegin() const noexcept { return begin(); }

    constexpr iterator end() noexcept { return iterator{nullptr}; }

    constexpr const_iterator end() const noexcept
    {
        return const_iterator{nullptr};
    }

    constexpr const_iterator cend() const noexcept { return end(); }

    constexpr bool empty() const noexcept { return m_begin == nullptr; }

    constexpr size_type size() const noexcept
    {
        size_type current{0U};
        const_iterator it{m_begin};

        while (it.get() != nullptr)
        {
            ++it;
            ++current;
        }
        return current;
    }

    void push_back(T* value)
    {
        value->next = nullptr;

        if (m_begin == nullptr)
        {
            // List is empty
            m_begin       = value;
            m_begin->prev = value;
        }
        else
        {
            // List is not empty
            value->prev         = m_begin->prev;
            m_begin->prev->next = value;
            m_begin->prev       = value;
        }
    }

    void push_back(T const& value)
    {
        T* new_value{Allocator::make_one(value)};
        push_back(new_value);
    }

    void push_back(T&& value)
    {
        T* new_value{Allocator::make_one(move(value))};
        push_back(new_value);
    }

    template <typename... Args>
    constexpr void emplace_back(Args&&... args)
    {
        T* new_value{Allocator::make_one(forward<Args>(args)...)};
        push_back(new_value);
    }

    void push_front(T* value)
    {
        if (m_begin == nullptr)
        {
            push_back(value);
        }
        else
        {
            value->prev   = m_begin->prev;
            value->next   = m_begin;
            m_begin->prev = value;
            m_begin       = value;
        }
    }

    void push_front(T const& value)
    {
        T* new_value{Allocator::make_one(value)};
        push_front(new_value);
    }

    void push_front(T&& value)
    {
        T* new_value{Allocator::make_one(move(value))};
        push_front(new_value);
    }

    T const& front() const { return *m_begin; }

    T& front() { return *m_begin; }

    T const& cfront() const { return front(); }

    T const& back() const { return *(m_begin->prev); }

    T& back() { return *(m_begin->prev); }

    T const& cback() const { return back(); }

    T* extract_back() noexcept
    {
        if (m_begin != nullptr)
        {
            auto* current_last{m_begin->prev};
            if (m_begin == m_begin->prev)
            {
                m_begin = nullptr;
            }
            else
            {
                m_begin->prev       = current_last->prev;
                m_begin->prev->next = nullptr;
            }

            return current_last;
        }
        return nullptr;
    }

    void pop_back()
    {
        T* extracted{extract_back()};
        if (extracted != nullptr)
        {
            delete extracted;
        }
    }

    void clear()
    {
        if (m_begin != nullptr)
        {
            auto current_size{size()};
            for (decltype(current_size) i{0U}; i < current_size; ++i)
            {
                pop_back();
            }
        }
    }

    T* extract_front() noexcept
    {
        if (m_begin != nullptr)
        {
            auto* current_first{m_begin};
            if (m_begin->next == nullptr)
            {
                m_begin = nullptr;
            }
            else
            {
                m_begin = m_begin->next;
            }

            return current_first;
        }
        return nullptr;
    }

    void pop_front()
    {
        T* extracted{extract_front()};
        if (extracted != nullptr)
        {
            delete extracted;
        }
    }

    iterator erase(iterator it)
    {
        if (m_begin != nullptr)
        {
            if (m_begin == it.get())
            {
                pop_front();
                return iterator{m_begin};
            }
            else if (m_begin->prev == it.get())
            {
                pop_back();
                return {};
            }
            else
            {
                it->prev->next = it->next;
                it->next->prev = it->prev;
                iterator r{it->next};
                delete it.get();
                return r;
            }
        }
        return {};
    }

    iterator find(T const& value, iterator first)
    {
        while (first != nullptr)
        {
            if (*first == value)
            {
                return first;
            }
            ++first;
        }
        return first;
    }

    const_iterator find(T const& value, const_iterator first) const
    {
        while (first != nullptr)
        {
            if (*first == value)
            {
                return first;
            }
            ++first;
        }
        return first;
    }

    const_iterator cfind(T const& value, const_iterator first) const
    {
        return find(value, first);
    }

    iterator find(T const& value) { return find(value, begin()); }

    const_iterator find(T const& value) const { return cfind(value, cbegin()); }

    const_iterator cfind(T const& value) const
    {
        return cfind(value, cbegin());
    }

    template <std::predicate<value_type> F>
    iterator find_if(F&& function, iterator first)
    {
        while (first != nullptr)
        {
            if ((forward<F>(function)(*first)))
            {
                return first;
            }
            ++first;
        }
        return first;
    }

    template <std::predicate<value_type> F>
    iterator find_if(F&& function)
    {
        return find_if(forward<F>(function), begin());
    }

    template <std::predicate<value_type const> F>
    const_iterator find_if(F&& function, const_iterator first) const
    {
        while (first != nullptr)
        {
            if ((forward<F>(function)(std::as_const(*first))))
            {
                return first;
            }
            ++first;
        }
        return first;
    }

    template <std::predicate<value_type const> F>
    const_iterator find_if(F&& function) const
    {
        return find_if(forward<F>(function), cbegin());
    }

    template <std::predicate<value_type const> F>
    const_iterator cfind_if(F&& function, const_iterator first) const
    {
        return find_if(forward<F>(function), first);
    }

    template <std::predicate<value_type const> F>
    const_iterator cfind_if(F&& function) const
    {
        return cfind_if(forward<F>(function), cbegin());
    }
};
}  // namespace htps
