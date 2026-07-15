#pragma once

#include <concepts>
#include <initializer_list>
#include <print>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

#include "book.hpp"
#include "concepts.hpp"
#include "heterogeneous_lookup.hpp"

namespace bookdb {

template <BookContainerLike BookContainer = std::vector<Book>>
class BookDatabase {
public:
    // TODO add requires for непрерывность (наличие метода data)
    //  Type aliases

    // Ваш код здесь
    // clang-format off
    using value_type                = typename BookContainer::value_type;//?
    using reference                 = typename BookContainer::reference;//?
    using const_reference           = typename BookContainer::const_reference;//?
    using pointer                   = typename BookContainer::pointer;//?
    using const_pointer             = typename BookContainer::const_pointer;//?
    using iterator                  = typename BookContainer::iterator;
    using const_iterator            = typename BookContainer::const_iterator;
    using reverse_iterator          = typename BookContainer::reverse_iterator;
    using const_reverse_iterator    = typename BookContainer::const_reverse_iterator;
    using difference_type           = typename BookContainer::difference_type;//?
    using size_type                 = typename BookContainer::size_type;
    using AuthorContainer           = typename std::unordered_set<std::string>;
    // clang-format on

    BookDatabase() = default;

    BookDatabase(std::initializer_list<Book> inlist) {
        this->books_ = inlist;
        for (auto &book : this->books_) {
            auto [author_it, inserted] = this->authors_.emplace(book._author);
            book._author = *author_it;
        }
    }

    std::span<const Book> GetBooks() const { return std::span<const Book>(this->books_.data(), this->books_.size()); }

    std::span<Book> GetBooks() { return std::span<Book>(this->books_.data(), this->books_.size()); }

    const AuthorContainer &GetAuthors() const { return this->authors_; }

    const AuthorContainer &GetAuthors() { return this->authors_; }

    void Clear() {
        books_.clear();
        authors_.clear();
    }

    // Standard container interface methods

    iterator begin() noexcept { return this->books_.begin(); }

    const_iterator begin() const noexcept { return this->books_.begin(); }

    const_iterator cbegin() const noexcept { return this->books_.cbegin(); }

    reverse_iterator rbegin() noexcept { return this->books_.rbegin(); }

    const_reverse_iterator rbegin() const noexcept { return this->books_.rbegin(); }

    const_reverse_iterator crbegin() const noexcept { return this->books_.crbegin(); }

    iterator end() noexcept { return this->books_.end(); }

    const_iterator end() const noexcept { return this->books_.end(); }

    const_iterator cend() const noexcept { return this->books_.cend(); }

    reverse_iterator rend() noexcept { return this->books_.rend(); }

    const_reverse_iterator rend() const noexcept { return this->books_.rend(); }

    const_reverse_iterator crend() const noexcept { return this->books_.crend(); }

    bool empty() const noexcept { return this->books_.empty(); }

    size_type size() const noexcept { return this->books_.size(); }

    void PushBack(const Book &book) {
        Book tmp_book(book);

        auto [tmp_it, inserted] = this->authors_.emplace(book._author);
        tmp_book._author = *tmp_it;
        this->books_.push_back(std::move(tmp_book));
    }

    void PushBack(Book &&book) {
        Book tmp_book(book);

        auto [tmp_it, inserted] = this->authors_.emplace(book._author);
        tmp_book._author = *tmp_it;
        this->books_.push_back(std::move(tmp_book));
    }

    template <typename... Args>
        requires std::constructible_from<Book, Args...>
    void EmplaceBack(Args &&...args) {
        auto ref = this->books_.emplace_back(args...);

        auto [tmp_it, inserted] = this->authors_.emplace(ref._author);
        ref._author = *tmp_it;
    }

private:
    BookContainer books_;
    AuthorContainer authors_;
};

}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::BookDatabase<std::vector<bookdb::Book>>> {
    template <typename FormatContext>
    auto format(const bookdb::BookDatabase<std::vector<bookdb::Book>> &db, FormatContext &fc) const {
        /*
        Раскомментируйте, когда bookdb::BookDatabase поддержит интерфейсы, доступные стандартным контейнерам
        (size/begin/...)

        format_to(fc.out(), "BookDatabase (size = {}): ", db.size());

        format_to(fc.out(), "Books:\n");
        for (const auto &book : db.GetBooks()) {
            format_to(fc.out(), "- {}\n", book);
        }

        format_to(fc.out(), "Authors:\n");
        for (const auto &author : db.GetAuthors()) {
            format_to(fc.out(), "- {}\n", author);
        }
        */
        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};
}  // namespace std
