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
export template <typename T, template <typename A> typename Allocator>
class basic_list final
{
    template <typename V>
    struct BasicListIntrusiveListElement
    {
        BasicListIntrusiveListElement* prev{nullptr};
        BasicListIntrusiveListElement* next{nullptr};

        V inner_element;

        BasicListIntrusiveListElement(V&& element) :
            inner_element{move(element)}
        {}

        BasicListIntrusiveListElement(V const& element) : inner_element{element}
        {}

        BasicListIntrusiveListElement(
            BasicListIntrusiveListElement&& element) noexcept = default;

        BasicListIntrusiveListElement(
            BasicListIntrusiveListElement const& element) = default;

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
        basic_list_intrusive<BasicListIntrusiveListElement<T>,
                             Allocator<BasicListIntrusiveListElement<T>>>;
    InternalContainer m_content;

public:
    using iterator =
        basic_list_iterator<BasicListIntrusiveListElement<T>>;  //< Iterator for
                                                                // the values
    using const_iterator = basic_list_const_iterator<
        BasicListIntrusiveListElement<T>>;  //< Iterator
                                            // pointing to const
                                            // values
    using reference       = T&;             //< Reference to member
    using rv_reference    = T&&;            //< r-value reference to member
    using const_reference = T const&;       //< Const reference to members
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

    explicit constexpr basic_list(const_reference data) : m_content{data} {}

    explicit constexpr basic_list(value_type data) : m_content{move(data)} {}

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

    explicit constexpr basic_list(std::initializer_list<value_type> ilist)
    {
        for (auto&& elem : ilist)
        {
            push_back(elem);
        }
    }

    constexpr basic_list(basic_list const& rhs) = default;

    constexpr basic_list(basic_list&& rhs) noexcept = default;

    constexpr basic_list& operator=(basic_list const& rhs) = default;

    constexpr basic_list& operator=(basic_list&& rhs) noexcept = default;

    constexpr bool operator==(basic_list const& rhs) const noexcept = default;

    constexpr void swap(basic_list& rhs) noexcept
    {
        std::swap(m_content, rhs.m_content);
    }

    constexpr iterator insert(iterator it, pointer p_element)
    {
        return m_content.insert(it, *p_element);
    }

    /**
     * @brief Insert an element in the list.
     * Insert an element at a given position in the list.
     * @param it Position where to insert the new element. nullptr means at
     * front.
     * @param element rvalue of the element to insert.
     * @return iterator to the new inserted element.
     */
    constexpr iterator insert(iterator it, rv_reference element)
    {
        return insert(it, Allocator<value_type>::make_one(move(element)));
    }

    constexpr iterator insert(iterator it, const_reference element)
    {
        return insert(it, Allocator<value_type>::make_one(element));
    }

    constexpr iterator begin() noexcept
    {
        return static_cast<iterator>(m_content.begin());
    }

    constexpr const_iterator begin() const noexcept
    {
        return m_content.begin();
    }

    constexpr const_iterator cbegin() const noexcept
    {
        return m_content.cbegin();
    }

    constexpr iterator end() noexcept
    {
        return static_cast<iterator>(m_content.end());
    }

    constexpr const_iterator end() const noexcept { return m_content.end(); }

    constexpr const_iterator cend() const noexcept { return m_content.cend(); }

    constexpr bool empty() const noexcept { return m_content.empty(); }

    constexpr size_type size() const noexcept { return m_content.size(); }

    void push_back(pointer value) { push_back(*value); }

    void push_back(const_reference value) { m_content.push_back(value); }

    void push_back(rv_reference value) { m_content.push_back(move(value)); }

    template <typename... Args>
    constexpr void emplace_back(Args&&... args)
    {
        m_content.emplace_back(forward<Args>(args)...);
    }

    void push_front(pointer value) { m_content.push_front(value); }

    void push_front(const_reference value) { m_content.push_front(value); }

    void push_front(rv_reference value) { m_content.push_front(move(value)); }

    const_reference front() const { return m_content.front().inner_element; }

    reference front() { return m_content.front().inner_element; }

    const_reference cfront() const { return front(); }

    const_reference back() const { return m_content.back(); }

    reference back() { return m_content.back().inner_element; }

    const_reference cback() const { return back(); }

    BasicListIntrusiveListElement<value_type>* extract_back() noexcept
    {
        return m_content.extract_back();
    }

    void pop_back() { m_content.pop_back(); }

    void clear() { m_content.clear(); }

    BasicListIntrusiveListElement<value_type>* extract_front() noexcept
    {
        return m_content.extract_front();
    }

    void pop_front()
    {
        auto* extracted{extract_front()};
        if (extracted != nullptr)
        {
            delete extracted;
        }
    }

    iterator erase(iterator it) { return m_content.erase(it); }

    iterator find(const_reference value, iterator first)
    {
        return m_content.find(value, first);
    }

    const_iterator find(const_reference value, const_iterator first) const
    {
        return m_content.cfind(value, first);
    }

    const_iterator cfind(const_reference value, const_iterator first) const
    {
        return find(value, first);
    }

    iterator find(const_reference value) { return find(value, begin()); }

    const_iterator find(const_reference value) const { return cfind(value, cbegin()); }

    const_iterator cfind(const_reference value) const
    {
        return cfind(value, cbegin());
    }
};

}  // namespace htps
