module;

#include <initializer_list>
#include <cassert>
#include <utility>

export module htypes:basic_list;

import :btypes;
import :allocator;
import :basic_list_intrusive;
import :basic_list_iterator;
import :basic_list_const_iterator;

namespace htps
{
/**
 * @brief Class implementing a list of nodes.
 * This basic implementation is the non-intrusive version. It uses the
 * non-intrusive version.
 * @tparam T Type of the element of the list.
 * @tparam Allocator Allocator policy class.
 */
export template <typename T, typename Allocator>
class basic_list final
{
    template <typename Type>
    struct BasicListIntrusiveListElement
    {
        BasicListIntrusiveListElement* prev{nullptr};
        BasicListIntrusiveListElement* next{nullptr};

        Type inner_element;

        BasicListIntrusiveListElement(T&& element) :
            inner_element{move(element)}
        {}

        BasicListIntrusiveListElement(T const& element) : inner_element{element}
        {}
/*
        template <typename... Args>
        BasicListIntrusiveListElement(Args&&... args) noexcept(
            //    noexcept(inner_element(forward<Args>(args)...))
            false) :
            inner_element{forward<Args>(args)...}
        {}
*/
        bool operator==(BasicListIntrusiveListElement const& rhs) const noexcept
        {
            return inner_element == rhs.inner_element;
        }
    };

    using InternalContainer =
        basic_list_intrusive<BasicListIntrusiveListElement<T>, Allocator>;
    InternalContainer m_content;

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
    constexpr basic_list() noexcept = default;

    explicit constexpr basic_list(T const& data) : m_content{data} {}

    explicit constexpr basic_list(T data) : m_content{move(data)} {}

    /**
     * @brief Construct from a couple of iterators
     * @note: In this case, the value for prev and next will be overwritten
     * @param[in] begin First element of the pair of iterators
     * @param[in] end One past the last element of the pair of iterators
     */
    constexpr basic_list(pointer begin, pointer end)
    {
        while (begin != end)
        {
            push_back(begin++);
        }
    }

    explicit constexpr basic_list(std::initializer_list<T> ilist)
    {
        for (auto&& elem : ilist)
        {
            push_back(elem);
        }
    }

    constexpr basic_list(basic_list const& rhs) { *this = rhs; }

    constexpr basic_list(basic_list&& rhs) noexcept : m_content{move(rhs)} {}

    constexpr bool operator==(basic_list const& rhs) const noexcept
    {
        return m_content == rhs.m_content;
    }

    constexpr basic_list& operator=(basic_list const& rhs)
    {
        m_content = rhs.m_content;
        return *this;
    }

    constexpr void swap(basic_list& rhs) noexcept
    {
        std::swap(m_content, rhs.m_content);
    }

    constexpr basic_list& operator=(basic_list&& rhs) noexcept
    {
        std::swap(m_content, rhs.m_content);
        return *this;
    }

    constexpr iterator insert(iterator it, T* p_element)
    {
        return m_content.insert(it, p_element);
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

    constexpr iterator begin() noexcept { return m_content.begin(); }

    constexpr const_iterator begin() const noexcept
    {
        return m_content.begin();
    }

    constexpr const_iterator cbegin() const noexcept
    {
        return m_content.cbegin();
    }

    constexpr iterator end() noexcept { return m_content.end(); }

    constexpr const_iterator end() const noexcept { return m_content.end(); }

    constexpr const_iterator cend() const noexcept { return m_content.cend(); }

    constexpr bool empty() const noexcept { return m_content.empty(); }

    constexpr size_type size() const noexcept { return m_content.size(); }

    void push_back(T* value) { push_back(*value); }

    void push_back(T const& value) { m_content.push_back(value); }

    void push_back(T&& value) { m_content.push_back(value); }

    template <typename... Args>
    constexpr void emplace_back(Args&&... args)
    {
        m_content.emplace_back(forward<Args>(args)...);
    }

    void push_front(T* value) { m_content.push_front(value); }

    void push_front(T const& value) { m_content.push_front(value); }

    void push_front(T&& value) { m_content.push_front(move(value)); }

    T const& front() const { return m_content.front().inner_element; }

    T& front() { return m_content.front().inner_element; }

    T const& cfront() const { return front(); }

    T const& back() const { return m_content.back(); }

    T& back() { return m_content.back().inner_element; }

    T const& cback() const { return back(); }

    T* extract_back() noexcept { return extract_back(); }

    void pop_back() { m_content.pop_back(); }

    void clear() { m_content.clear(); }
};
}  // namespace htps
