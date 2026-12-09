#ifndef SUISEN_SUBSTRING_SET
#define SUISEN_SUBSTRING_SET

#include <iterator>

#include "library/string/suffix_automaton.hpp"

namespace suisen {

/**
 * Constant set of all substrings
 */
template <typename T>
class SubstringSet {
    public:
        using value_type = typename SuffixAutomaton<T>::sequence_type;
        using size_type = long long;
        using difference_type = size_type;

        // create empty set
        SubstringSet() : SubstringSet(value_type{}) {}

        // create set of all substrings in `s`
        SubstringSet(const value_type &s) {
            build(s);
        }

        // build set of all substrings in `s`
        void build(const value_type &s) {
            sa = SuffixAutomaton(s);
            dp.resize(sa.nodes.size(), size_type(1));
            for (const int u : sa.topological_order(/* reversed = */true)) {
                for (const auto &p : sa.nodes[u].nxt) dp[u] += dp[p.second];
            }
        }

        size_type size() const {
            return dp[0];
        }

        bool contains(const value_type &t) const {
            return sa.accept(t);
        }

        // the k'th lexicographically smallest substring, O(|return value|).
        value_type operator[](size_type k) const {
            assert(0 <= k and k < dp[0]);
            int cur = 0;
            value_type res;
            while (k--) {
                for (const auto &[e, v] : sa.nodes[cur].nxt) {
                    if (k < dp[v]) {
                        res.push_back(e);
                        cur = v;
                        break;
                    } else {
                        k -= dp[v];
                    }
                }
            }
            return res;
        }
        // the k'th lexicographically smallest substring, O(|return value|).
        value_type kth_element(size_type k) const {
            return (*this)[k];
        }

        // #{ s | s < t, s is in this set }, O(|min(t, max_substr_len)|).
        size_type count_lt(const value_type &t) const {
            size_type res = 0;
            int cur = 0;
            for (const T& c : t) {
                ++res;
                auto it_r = sa.nodes[cur].nxt.lower_bound(c);
                for (auto it_l = sa.nodes[cur].nxt.begin(); it_l != it_r; ++it_l) {
                    res += dp[it_l->second];
                }
                if (it_r == sa.nodes[cur].nxt.end() or it_r->first != c) break;
                cur = it_r->second;
            }
            return res;
        }
        // #{ s | s <= t, s is in this set }, O(min(|t|, max_substr_len)).
        size_type count_leq(const value_type &t) const {
            return count_lt(t) + contains(t);
        }
        // #{ s | s > t, s is in this set }, O(min(|t|, max_substr_len)).
        size_type count_gt(const value_type &t) const {
            return size() - count_leq(t);
        }
        // #{ s | s >= t, s is in this set }, O(min(|t|, max_substr_len)).
        size_type count_geq(const value_type &t) const {
            return size() - count_lt(t);
        }
        // #{ s | l <= s <= r, s is in this set }, O(min(|t|, max_substr_len)).
        size_type count_range(const value_type &l, const value_type &r) const {
            return l >= r ? 0 : count_lt(r) - count_lt(l);
        }

        // min { s | s >= t, s is in this set }, O(|return value| + min(|t|, max_substr_len))
        value_type min_geq(const value_type &t) const {
            return (*this)[count_lt(t)];
        }
        // min { s | s > t, s is in this set }, O(|return value| + min(|t|, max_substr_len))
        value_type min_gt(const value_type &t) const {
            return (*this)[count_leq(t)];
        }
        // max { s | s < t, s is in this set }, O(|return value| + min(|t|, max_substr_len))
        value_type max_lt(const value_type &t) const {
            return (*this)[count_lt(t) - 1];
        }
        // max { s | s <= t, s is in this set }, O(|return value| + min(|t|, max_substr_len))
        value_type max_leq(const value_type &t) const {
            return (*this)[count_leq(t) - 1];
        }

    private:
        // Reading a substring constructs its value. Moving between ranks takes O(1).
        template <bool Reversed>
        class Iterator {
            public:
                using value_type = typename SubstringSet::value_type;
                using difference_type = typename SubstringSet::difference_type;
                using reference = value_type;
                // Use rank arithmetic for legacy std::advance and std::distance.
                // Dereference returns a value, unlike a C++17 forward iterator's reference.
                using iterator_category = std::random_access_iterator_tag;
                using iterator_concept = std::random_access_iterator_tag;

                struct pointer {
                    value_type value;
                    const value_type* operator->() const { return &value; }
                };

                Iterator() = default;
                Iterator(const SubstringSet *st, size_type k) : st(st), k(k) {}

                value_type operator*() const {
                    return st->kth_element(Reversed ? st->size() - 1 - k : k);
                }
                pointer operator->() const { return { **this }; }
                value_type operator[](difference_type d) const { return *(*this + d); }

                auto& operator++() { ++k; return *this; }
                auto& operator--() { --k; return *this; }
                Iterator operator++(int) { return { st, k++ }; }
                Iterator operator--(int) { return { st, k-- }; }
                auto& operator+=(difference_type d) { k += d; return *this; }
                auto& operator-=(difference_type d) { k -= d; return *this; }

                Iterator operator+(difference_type d) const { return { st, k + d }; }
                friend Iterator operator+(difference_type d, const Iterator &it) { return it + d; }
                Iterator operator-(difference_type d) const { return { st, k - d }; }
                difference_type operator-(const Iterator &other) const { return k - other.k; }

                bool operator==(const Iterator& other) const { return st == other.st and k == other.k; }
                bool operator!=(const Iterator& other) const { return not (*this == other); }
                bool operator< (const Iterator& other) const { return k <  other.k; }
                bool operator<=(const Iterator& other) const { return k <= other.k; }
                bool operator> (const Iterator& other) const { return k >  other.k; }
                bool operator>=(const Iterator& other) const { return k >= other.k; }

            protected:
                const SubstringSet *st = nullptr;
                size_type k = 0;
        };

    public:
        using SubstringSetIterator = Iterator<false>;
        using ReversedSubstringSetIterator = Iterator<true>;

        using iterator = SubstringSetIterator;
        using reverse_iterator = ReversedSubstringSetIterator;
        using const_iterator = iterator;
        using const_reverse_iterator = reverse_iterator;

        auto begin()   const { return iterator { this, 0LL }; }
        auto end()     const { return iterator { this, size() }; }
        auto cbegin()  const { return begin(); }
        auto cend()    const { return end(); }
        auto rbegin()  const { return reverse_iterator { this, 0LL }; }
        auto rend()    const { return reverse_iterator { this, size() }; }
        auto crbegin() const { return rbegin(); }
        auto crend()   const { return rend(); }

        // O(|min(t, max_substr_len)|).
        auto lower_bound(const value_type &t) const {
            return iterator { this, count_lt(t) };
        }
        // O(|min(t, max_substr_len)|).
        auto upper_bound(const value_type &t) const {
            return iterator { this, count_leq(t) };
        }

        // O(|min(t, max_substr_len)|).
        auto find(const value_type &t) const {
            auto it = lower_bound(t);
            if (it == end() or t != *it) return end();
            return it;
        }

    private:
        SuffixAutomaton<T> sa;
        std::vector<size_type> dp;
};

template <typename T>
SubstringSet(std::vector<T>) -> SubstringSet<T>;

SubstringSet(std::string) -> SubstringSet<char>;

} // namespace suisen


#endif // SUISEN_SUBSTRING_SET
