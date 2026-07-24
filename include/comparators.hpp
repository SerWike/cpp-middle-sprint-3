#pragma once

#include "book.hpp"

namespace bookdb::comp {

struct LessByAuthor {
    bool operator()(const Book &a, const Book &b) { return a._author < b._author; }
};

struct LessByTitle {
    bool operator()(const Book &a, const Book &b) { return a._title < b._title; }
};

struct LessByYear {
    bool operator()(const Book &a, const Book &b) { return a._year < b._year; }
};

struct LessByGenre {
    bool operator()(const Book &a, const Book &b) {
        return bookdb::GenreToString(a._genre) < bookdb::GenreToString(b._genre);
    }
};

struct LessByRating {
    bool operator()(const Book &a, const Book &b) { return a._rating < b._rating; }
};

struct LessByReadCount {
    bool operator()(const Book &a, const Book &b) { return a._read_count < b._read_count; }
};

}  // namespace bookdb::comp