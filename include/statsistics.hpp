#pragma once

#include <algorithm>
#include <flat_map>
#include <functional>
#include <iterator>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string_view>

#include "book.hpp"
#include "book_database.hpp"
#include "comparators.hpp"
#include "concepts.hpp"

#include <utility>

namespace bookdb {

template <BookContainerLike T, typename Comparator = TransparentStringLess>
auto buildAuthorHistogramFlat(const BookDatabase<T> &cont, Comparator comp = {}) {
    std::flat_map<std::string_view, int, Comparator> result;
    if (cont.empty())
        return result;

    std::vector<std::string_view> res_keys(cont.GetAuthors().begin(), cont.GetAuthors().end());
    std::sort(res_keys.begin(), res_keys.end(), comp);

    result.replace(std::move(res_keys), std::vector<int>(cont.GetAuthors().size(), 0));

    for (const auto &el : result) {
        el.second = std::count_if(cont.begin(), cont.end(),
                                  [&el](const bookdb::Book &book) { return el.first == book._author; });
    }

    return result;
}

template <BookIterator It, BookSentinel<It> Sent>
auto calculateGenreRatings(It first, Sent last) {
    std::flat_map<bookdb::Genre, std::pair<int, double>> temp;

    bookdb::Genre iter_genre = bookdb::Genre::Unknown;
    for (auto iter = first; iter != last; ++iter) {
        iter_genre = (*iter)._genre;

        if (!temp.contains(iter_genre))
            temp.insert(std::make_pair(iter_genre, std::make_pair(0, 0)));

        ++temp[iter_genre].first;
        temp[iter_genre].second += (*iter)._rating;
    }

    std::flat_map<bookdb::Genre, double> result;
    std::transform(temp.begin(), temp.end(), std::inserter(result, result.begin()), [](const auto &entry) {
        return std::make_pair(entry.first, entry.second.second / entry.second.first);
    });

    return result;
}

template <BookContainerLike T>
double calculateAverageRating(const BookDatabase<T> &books) {
    if (books.size() == 0)
        return 0;

    double sum_rating = std::accumulate(books.begin(), books.end(), 0.0,
                                        [](double sum, const Book &book) { return sum + book._rating; });

    return sum_rating / books.size();
}

template <BookContainerLike T>
auto sampleRandomBooks(const BookDatabase<T> &cont, size_t num) {
    if (cont.size() < num)
        throw std::runtime_error("Invalid parameter");

    std::vector<std::reference_wrapper<const Book>> result;
    if (num <= 0 || cont.size() == 0)
        return result;

    std::sample(cont.begin(), cont.end(), std::back_inserter(result), num, std::mt19937{std::random_device{}()});

    return result;
}

template <BookContainerLike T, typename Comparator>
auto getTopNBy(BookDatabase<T> &cont, size_t num, Comparator comp) {
    if (cont.size() < num)
        throw std::runtime_error("Invalid parameter");

    std::sort(cont.begin(), cont.end(), comp);

    auto first = cont.rbegin();
    auto last = first;
    std::advance(last, num);

    return std::vector<std::reference_wrapper<const Book>>(first, last);
}

}  // namespace bookdb
