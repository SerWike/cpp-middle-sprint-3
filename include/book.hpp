#pragma once

#include <format>
#include <stdexcept>
#include <string_view>

namespace bookdb {

enum class Genre { Fiction, NonFiction, SciFi, Biography, Mystery, Unknown };

constexpr Genre GenreFromString(std::string_view s) noexcept {
    // Ваш код здесь
    if (s == "Fiction")
        return Genre::Fiction;
    else if (s == "NonFiction")
        return Genre::NonFiction;
    else if (s == "SciFi")
        return Genre::SciFi;
    else if (s == "Biography")
        return Genre::Biography;
    else if (s == "Mystery")
        return Genre::Mystery;
    else
        return Genre::Unknown;
}

const std::string GenreToString(const Genre genre) noexcept {
    // Ваш код здесь
    if (genre == Genre::Fiction)
        return "Fiction";
    else if (genre == Genre::NonFiction)
        return "NonFiction";
    else if (genre == Genre::SciFi)
        return "SciFi";
    else if (genre == Genre::Biography)
        return "Biography";
    else if (genre == Genre::Mystery)
        return "Mystery";
    else
        return "Unknown";
}

struct Book {
    std::string_view _author;
    std::string _title;

    int _year;
    Genre _genre;
    double _rating;
    int _read_count;

    constexpr Book() = default;
    // clang-format off
    constexpr Book( const std::string_view author,
                    const std::string_view title,
                    const int year,
                    const std::string_view genre,
                    const double rating,
                    const int read_count) noexcept :    _author(author),
                                                        _title(title),
                                                        _year(year),
                                                        _genre(GenreFromString(genre)),
                                                        _rating(rating),
                                                        _read_count(read_count) {}
    constexpr Book( const std::string_view author,
                    const std::string_view title,
                    const int year,
                    const Genre genre,
                    const double rating,
                    const int read_count) noexcept :    _author(author),
                                                        _title(title),
                                                        _year(year),
                                                        _genre(genre),
                                                        _rating(rating),
                                                        _read_count(read_count) {}
    // clang-format on

    bool operator==(const Book &other) const {
        if (_author != other._author)
            return false;
        if (_title != other._title)
            return false;
        if (_genre != other._genre)
            return false;
        if (_rating != other._rating)
            return false;
        if (_read_count != other._read_count)
            return false;

        return true;
    }

    bool operator==(Book &&other) {
        if (this->_author != other._author)
            return false;
        if (this->_title != other._title)
            return false;
        if (this->_genre != other._genre)
            return false;
        if (this->_rating != other._rating)
            return false;
        if (this->_read_count != other._read_count)
            return false;

        return true;
    }
};
}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::Genre, char> {
    template <typename FormatContext>
    auto format(const bookdb::Genre g, FormatContext &fc) const {
        std::string genre_str;

        // clang-format off
        using bookdb::Genre;
        switch (g) {
            case Genre::Fiction:    genre_str = "Fiction"; break;
            case Genre::Mystery:    genre_str = "Mystery"; break;
            case Genre::NonFiction: genre_str = "NonFiction"; break;
            case Genre::SciFi:      genre_str = "SciFi"; break;
            case Genre::Biography:  genre_str = "Biography"; break;
            case Genre::Unknown:    genre_str = "Unknown"; break;
            default:
                throw logic_error{"Unsupported bookdb::Genre"};
            }
        // clang-format on
        return format_to(fc.out(), "{}", genre_str);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<bookdb::Book, char> {
    template <typename FormatContext>
    auto format(const bookdb::Book book, FormatContext &fc) const {
        return format_to(fc.out(),
                         "\n"
                         "Author:       {}\n"
                         "Title:        {}\n"
                         "Year:         {}\n"
                         "Genre:        {}\n"
                         "Rating:       {}\n"
                         "Read count:   {}\n",
                         book._author, book._title, book._year, book._genre, book._rating, book._read_count);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

}  // namespace std
