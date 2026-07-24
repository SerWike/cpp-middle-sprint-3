#pragma once

#include <algorithm>
#include <functional>
#include <iterator>

#include "book.hpp"
#include "concepts.hpp"

namespace bookdb {

constexpr decltype(auto) YearBetween(int start, int end) {
    return [start, end](const Book &book) { return start <= book._year && book._year <= end; };
}

constexpr decltype(auto) RatingAbove(double min_rating) {
    return [min_rating](const Book &book) { return book._rating > min_rating; };
}

constexpr decltype(auto) GenreIs(Genre genre) {
    return [genre](const Book &book) { return book._genre == genre; };
}

template <BookPredicate... Preds>
constexpr decltype(auto) all_of(Preds... preds) {
    return [=](const Book &book) { return (preds(book) && ...); };
}

template <BookPredicate... Preds>
constexpr decltype(auto) any_of(Preds... preds) {
    return [=](const Book &book) { return (preds(book) || ...); };
}

template <BookIterator It, BookSentinel<It> Sent, BookPredicate Pred>
auto filterBooks(It first, Sent last, Pred pred) {
    std::vector<std::reference_wrapper<const Book>> result;

    std::copy_if(first, last, std::back_inserter(result), pred);

    return result;
}

}  // namespace bookdb