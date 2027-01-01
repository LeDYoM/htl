#include "catch_include.hpp"

import htypes;

using namespace htps;

struct IntrusiveListElement
{
    IntrusiveListElement* prev;
    IntrusiveListElement* next;
    int32_t data;

    IntrusiveListElement(int32_t _) : data{_} {}

    bool operator==(IntrusiveListElement const& rhs) const noexcept
    {
        return data == rhs.data;
    }
};

TEST_CASE("list_intrusive::list_intrusive default constructor",
          "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v;
    CHECK(v.empty());
    CHECK(v.size() == 0U);
}

TEST_CASE("list_intrusive::list_intrusive pointer pair constructor",
          "[htypes][list_intrusive]")
{
    IntrusiveListElement data[] = {0, 1, 2, 3, 4, 5};
    list_intrusive<IntrusiveListElement> v(&data[0], &data[6]);

    CHECK(v.size() == 6U);
    CHECK(v.front() == 0);
    CHECK(v.back() == 5);
}

TEST_CASE("list_intrusive::list_intrusive initializer_list constructor",
          "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v{0, 1, 2, 3, 4, 5};

    CHECK(v.size() == 6U);
    CHECK(v.front() == 0);
    CHECK(v.back() == 5);
}

TEST_CASE("list_intrusive::comparison operations", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v;
    CHECK(v.empty());
    CHECK(v.size() == 0U);

    v.push_back(IntrusiveListElement{0});
    CHECK(v.size() == 1U);
    v.push_back(1);
    CHECK(v.size() == 2U);
    v.push_back(2);
    CHECK(v.size() == 3U);
    v.push_back(3);

    CHECK_FALSE(v.empty());
    CHECK(v.size() == 4U);

    int counter{0};
    for (auto&& element : v)
    {
        CHECK(element == counter++);
    }
    CHECK(counter == 4);

    list_intrusive<IntrusiveListElement> v2;
    CHECK(v2.empty());
    CHECK(v2.size() == 0U);

    v2.push_back(IntrusiveListElement{0});
    v2.push_back(1);
    v2.push_back(2);
    v2.push_back(3);

    CHECK_FALSE(v2.empty());
    CHECK(v2.size() == 4U);

    int counter2{0};
    for (auto&& element : v2)
    {
        CHECK(element == counter2++);
    }
    CHECK(counter2 == 4);

    CHECK(v == v2);
    CHECK_FALSE(v != v2);

    v.push_back(4);
    CHECK(v != v2);
    CHECK_FALSE(v == v2);

    v2.push_back(4);
    CHECK(v == v2);
    CHECK_FALSE(v != v2);

    v.clear();
    v2.clear();

    CHECK(v.empty());
    CHECK(v2.empty());
    CHECK(v == v2);
    CHECK_FALSE(v != v2);
}

TEST_CASE("list_intrusive::copy", "[htypes][list_intrusive]")
{
    {
        list_intrusive<IntrusiveListElement> v;
        list_intrusive<IntrusiveListElement> v2{v};
        CHECK(v.empty());
        CHECK(v2.empty());
        CHECK(v == v2);
        CHECK_FALSE(v != v2);
        v2.push_back(1);
        v.push_back(2);
        v2 = v;
        CHECK(v.front() == 2);
        CHECK(v2.front() == 2);
        CHECK(v == v2);
    }

    {
        list_intrusive<IntrusiveListElement> v;
        v.push_back(IntrusiveListElement{0});
        v.push_back(1);
        v.push_back(2);
        v.push_back(3);

        list_intrusive<IntrusiveListElement> v2{v};
        CHECK_FALSE(v.empty());
        CHECK_FALSE(v2.empty());
        CHECK(v == v2);
        CHECK_FALSE(v != v2);
        CHECK(v.size() == 4U);
        CHECK(v2.size() == 4U);

        v.push_back(4);
        v2 = v;
        CHECK(v == v2);
        CHECK_FALSE(v != v2);
        CHECK(v.size() == 5U);
        CHECK(v2.size() == 5U);

        v2.pop_back();
        CHECK_FALSE(v == v2);
        CHECK(v != v2);
        CHECK(v.size() == 5U);
        CHECK(v2.size() == 4U);
    }
}

TEST_CASE("list_intrusive::move", "[htypes][list_intrusive]")
{
    {
        list_intrusive<IntrusiveListElement> v;
        list_intrusive<IntrusiveListElement> v2{move(v)};
        CHECK(v.empty());
        CHECK(v2.empty());
        CHECK(v == v2);
        CHECK_FALSE(v != v2);
        v2.push_back(1);
        v.push_back(2);
        v2 = move(v);
        CHECK(v2.front() == 2);
    }

    {
        list_intrusive<IntrusiveListElement> v;
        v.push_back(IntrusiveListElement{0});
        v.push_back(1);
        v.push_back(2);
        v.push_back(3);

        list_intrusive<IntrusiveListElement> v2{v};
        CHECK_FALSE(v.empty());
        CHECK_FALSE(v2.empty());
        CHECK(v == v2);
        CHECK_FALSE(v != v2);
        CHECK(v.size() == 4U);
        CHECK(v2.size() == 4U);

        v.push_back(4);
        v2 = move(v);
        CHECK_FALSE(v == v2);
        CHECK(v != v2);
        CHECK(v.size() == 4U);
        CHECK(v2.size() == 5U);

        v2.pop_back();
        CHECK(v == v2);
        CHECK_FALSE(v != v2);
        CHECK(v.size() == 4U);
        CHECK(v2.size() == 4U);

        v2.clear();
        v2 = move(v);
        CHECK(v.empty());
        CHECK_FALSE(v2.empty());
        CHECK(v2.size() == 4U);
        v2.push_back(10);
        CHECK(v.empty());
        CHECK_FALSE(v2.empty());
        CHECK(v2.size() == 5U);
    }
}

TEST_CASE("list_intrusive::push_back", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v;

    v.push_back(1);
    CHECK_FALSE(v.empty());
    CHECK(v.size() == 1U);

    int t = 2;
    v.push_back(move(t));
    CHECK_FALSE(v.empty());
    CHECK(v.size() == 2U);

    t = 3;
    v.push_back(t);
    CHECK_FALSE(v.empty());
    CHECK(v.size() == 3U);

    v.emplace_back(4);
    CHECK_FALSE(v.empty());
    CHECK(v.size() == 4U);
}

TEST_CASE("list_intrusive::sawp", "[htypes][list_intrusive]")
{
    {
        list_intrusive<IntrusiveListElement> v;
        list_intrusive<IntrusiveListElement> v2;

        v.push_back(1);
        v.push_back(2);
        v.push_back(3);
        v.push_back(4);
        v.push_back(5);

        CHECK(v.size() == 5U);
        CHECK(v2.size() == 0U);

        std::swap(v, v2);
        CHECK(v2.size() == 5U);
        CHECK(v.size() == 0U);
    }
    {
        list_intrusive<IntrusiveListElement> v;
        list_intrusive<IntrusiveListElement> v2;

        v.push_back(1);
        v.push_back(2);
        v.push_back(3);
        v.push_back(4);
        v.push_back(5);

        CHECK(v.size() == 5U);
        CHECK(v2.size() == 0U);

        v.swap(v2);
        CHECK(v2.size() == 5U);
        CHECK(v.size() == 0U);
    }
}

TEST_CASE("list_intrusive::push_front", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v;

    CHECK(v.empty());
    CHECK(v.size() == 0U);

    v.push_front(1);
    CHECK_FALSE(v.empty());
    CHECK(v.size() == 1U);

    v.push_front(2);
    CHECK(v.size() == 2U);

    v.push_front(3);
    CHECK(v.size() == 3U);

    v.push_front(4);
    CHECK(v.size() == 4U);

    CHECK(v == list_intrusive<IntrusiveListElement>{4, 3, 2, 1});
}

TEST_CASE("list_intrusive::insert", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v{0, 1, 2, 3, 4, 5};

    CHECK(v.size() == 6U);
    CHECK(v.front() == 0);
    CHECK(v.back() == 5);

    auto it{v.begin()};
    it++;

    auto iterator{v.insert(it, 10)};
    CHECK(*iterator == 10);
    CHECK(*(--iterator) == 1);
    CHECK(*(++(++iterator)) == 2);

    CHECK(v.size() == 7U);
    CHECK(v.front() == 0);
    CHECK(v.back() == 5);

    CHECK(v == list_intrusive<IntrusiveListElement>{0, 1, 10, 2, 3, 4, 5});

    auto iterator_float{v.insert(v.end(), 11)};

    CHECK(v == list_intrusive<IntrusiveListElement>{11, 0, 1, 10, 2, 3, 4, 5});
}

TEST_CASE("list_intrusive::iteration", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v{11, 0, 1, 10, 2, 3, 4, 5};

    {
        v.push_back(6);
        v.push_front(12);

        CHECK(v.size() == 10U);
        CHECK_FALSE(v.empty());

        auto it{v.cbegin()};
        static_assert(std::is_same_v<
                      decltype(it),
                      list_intrusive<IntrusiveListElement>::const_iterator>);

        CHECK((*it++) == 12);
        CHECK((*it++) == 11);
        CHECK((*it++) == 0);
        CHECK((*it++) == 1);
        CHECK((*it++) == 10);
        CHECK((*it++) == 2);
        CHECK((*it++) == 3);
        CHECK((*it++) == 4);
        CHECK((*it++) == 5);
        CHECK((*it++) == 6);
        CHECK(it == v.cend());
    }

    {
        auto it_last{--(v.cbegin())};
        CHECK((*it_last--) == 6);
        CHECK((*it_last--) == 5);
        CHECK((*it_last--) == 4);
        CHECK((*it_last--) == 3);
        CHECK((*it_last--) == 2);
        CHECK((*it_last--) == 10);
        CHECK((*it_last--) == 1);
        CHECK((*it_last--) == 0);
        CHECK((*it_last--) == 11);
        CHECK((*it_last--) == 12);
        CHECK(it_last == --v.cbegin());
    }
}

TEST_CASE("list_intrusive::extract_back", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v{0, 1, 2, 3, 4, 5};
    int32_t val{5};

    while (v.size() > 1U)
    {
        IntrusiveListElement* element{v.extract_back()};
        CHECK(element->data == val--);
    }

    CHECK(val == 0);
    CHECK(v.size() == 1U);
    CHECK(v.front() == 0);
}

TEST_CASE("list_intrusive::extract_front", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v{0, 1, 2, 3, 4, 5};
    int32_t val{0};

    while (v.size() > 1U)
    {
        IntrusiveListElement* element{v.extract_front()};
        CHECK(element->data == val++);
    }

    CHECK(val == 5);
    CHECK(v.size() == 1U);
    CHECK(v.front() == 5);
}

TEST_CASE("list_intrusive::erase", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    auto it{++(++(++(++v.begin())))};
    CHECK(*it == 4);

    auto it_erased{v.erase(it)};
    CHECK(*it_erased == 5);

    it        = ++it_erased;
    it_erased = v.erase(it);
    CHECK(*it_erased == 7);
}

TEST_CASE("list_intrusive::find", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    for (int32_t i{0}; i < 10; ++i)
    {
        auto it{v.find(i)};
        CHECK(*it == i);
    }

    auto it_base{v.begin()};
    for (int32_t i{0}; i < 10; ++i)
    {
        auto it{v.find(i, it_base)};
        CHECK(*it == i);
        it_base = it;
    }

    CHECK(v.find(11) == v.end());

    v.clear();

    CHECK(v.find(0) == v.end());
}

TEST_CASE("list_intrusive::cfind", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    for (int32_t i{0}; i < 10; ++i)
    {
        auto it{v.cfind(i)};
        CHECK(*it == i);
    }

    auto it_base{v.cbegin()};
    for (int32_t i{0}; i < 10; ++i)
    {
        auto it{v.cfind(i, it_base)};
        CHECK(*it == i);
        it_base = it;
    }

    CHECK(v.cfind(11) == v.cend());

    v.clear();

    CHECK(v.cfind(0) == v.cend());
}

TEST_CASE("list_intrusive::find_if", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    for (int32_t i{0}; i < 10; ++i)
    {
        auto it{v.find_if(
            [i](IntrusiveListElement const value) { return value.data == i; })};
        CHECK(*it == i);
    }

    auto it_base{v.cbegin()};
    for (int32_t i{0}; i < 10; ++i)
    {
        auto it{v.cfind_if(
            [i](IntrusiveListElement const value) { return value.data == i; },
            it_base)};
        CHECK(*it == i);
        it_base = it;
    }

    CHECK(v.cfind_if([](IntrusiveListElement const value) {
        return value.data == 11;
    }) == v.cend());

    v.clear();

    CHECK(v.cfind_if([](IntrusiveListElement const value) {
        return value.data == 0;
    }) == v.cend());
}

TEST_CASE("list_intrusive::combination", "[htypes][list_intrusive]")
{
    list_intrusive<IntrusiveListElement> v{0};
    CHECK(v.size() == 1U);
    CHECK(v.erase(v.begin()) == v.end());

    CHECK(v.size() == 0U);
    CHECK(v.empty());

    auto it{v.insert(v.begin(), IntrusiveListElement{0})};
    CHECK(*it == 0);
}
