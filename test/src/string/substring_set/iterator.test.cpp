#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_1_A"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <string>
#include <type_traits>
#include <vector>

#include "library/string/substring_set.hpp"

template <typename Iterator>
void test_iterator(const Iterator first, const Iterator last, const std::vector<std::string> &expected) {
    using category = typename std::iterator_traits<Iterator>::iterator_category;
    static_assert(std::is_same_v<category, std::random_access_iterator_tag>);
#ifdef __cpp_lib_ranges
    static_assert(std::random_access_iterator<Iterator>);
#endif
    assert(Iterator{} == Iterator{});
    assert(std::vector<std::string>(first, last) == expected);
    const auto size = static_cast<long long>(expected.size());
    assert(std::distance(first, last) == size);
    assert(std::distance(last, first) == -size);
    assert(*std::prev(last) == expected.back());
    assert(first + (last - first) == last);
    assert(*(last - 1) == expected.back());
    assert(last[-1] == expected.back());
    assert(std::find(first, last, expected[1]) == 1 + first);
    assert((first + 1)->compare(expected[1]) == 0);

    auto it = first;
    assert(*it++ == expected[0]);
    assert(*it-- == expected[1]);
    assert((it += 2) == first + 2);
    assert((it -= 2) == first);

    it = last;
    std::advance(it, -2);
    assert(*it == expected[expected.size() - 2]);
    assert(std::next(last, -2) == it);
}

int main() {
    const suisen::SubstringSet<char> substrings("aba");
    test_iterator(substrings.cbegin(), substrings.cend(), { "", "a", "ab", "aba", "b", "ba" });
    test_iterator(substrings.crbegin(), substrings.crend(), { "ba", "b", "aba", "ab", "a", "" });
    assert(substrings.find("ab") == substrings.begin() + 2);
    assert(substrings.find("aa") == substrings.end());

    std::cout << "Hello World\n";
}
