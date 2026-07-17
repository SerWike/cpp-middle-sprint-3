#pragma once

#include <concepts>
#include <iterator>

#include "book.hpp"

namespace bookdb {

template <typename T>
concept BookContainerLike = requires(T t) {
    typename T::value_type;
    requires std::same_as<typename T::value_type, Book>;

    typename T::reference;
    typename T::const_reference;
    typename T::iterator;
    typename T::const_iterator;
    typename T::reverse_iterator;
    typename T::const_reverse_iterator;
    typename T::difference_type;
    typename T::size_type;

    { t.begin() } -> std::forward_iterator;
    { t.end() } -> std::forward_iterator;
    { t.size() } -> std::integral;
    t.data();
};

template <typename T>
concept BookIterator = requires(T it) {
    typename std::iterator_traits<T>::value_type;
    typename std::iterator_traits<T>::difference_type;
    typename std::iterator_traits<T>::iterator_category;
};

template <typename S, typename I>
concept BookSentinel = requires(S s, I it) {
    { s == it } -> std::convertible_to<bool>;
    { it == s } -> std::convertible_to<bool>;
    { s != it } -> std::convertible_to<bool>;
    { it != s } -> std::convertible_to<bool>;
};

template <typename P>
concept BookPredicate = requires(P pred, const Book &book) {
    { pred(book) } -> std::convertible_to<bool>;
};

template <typename C>
concept BookComparator = requires(C comp, const Book &a, const Book &b) {
    // Бинарное сравнение двух книг
    { comp(a, b) } -> std::convertible_to<bool>;
};

}  // namespace bookdb