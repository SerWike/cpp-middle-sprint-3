#include "book.hpp"
#include "book_database.hpp"
#include "comparators.hpp"
#include "filters.hpp"
#include "statsistics.hpp"
#include <gtest/gtest.h>

TEST(TestDB, Construct) {
    bookdb::BookDatabase db;

    ASSERT_TRUE(db.empty());
}

TEST(TestDB, InitializerList) {

    bookdb::Book book_one = {"George Orwell", "1984", 1949, bookdb::Genre::SciFi, 4., 190};
    bookdb::Book book_two = {"F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120};

    bookdb::BookDatabase db{book_one, book_two};

    ASSERT_FALSE(db.empty());

    auto books = db.GetBooks();
    auto authors = db.GetAuthors();

    ASSERT_EQ(book_one, books[0]);
    ASSERT_EQ(book_two, books[1]);

    bookdb::BookDatabase<>::AuthorContainer current_authors = {"F. Scott Fitzgerald", "George Orwell"};

    ASSERT_EQ(current_authors, authors);
}

TEST(TestDB, PushBack) {

    bookdb::Book book_one = {"George Orwell", "1984", 1949, bookdb::Genre::SciFi, 4., 190};
    bookdb::Book book_two = {"F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120};

    bookdb::BookDatabase db;

    db.PushBack(book_one);
    db.PushBack({"F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120});

    ASSERT_FALSE(db.empty());

    auto books = db.GetBooks();
    auto authors = db.GetAuthors();

    ASSERT_EQ(book_one, books[0]);
    ASSERT_EQ(book_two, books[1]);

    bookdb::BookDatabase<>::AuthorContainer current_authors = {"F. Scott Fitzgerald", "George Orwell"};

    ASSERT_EQ(current_authors, authors);
}

TEST(TestDB, EmplaceBack) {

    bookdb::Book book_one = {"George Orwell", "1984", 1949, bookdb::Genre::SciFi, 4., 190};
    bookdb::Book book_two = {"F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120};

    bookdb::BookDatabase db;

    db.EmplaceBack("George Orwell", "1984", 1949, bookdb::Genre::SciFi, 4., 190);
    db.EmplaceBack("F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120);

    ASSERT_FALSE(db.empty());

    auto books = db.GetBooks();
    auto authors = db.GetAuthors();

    ASSERT_EQ(book_one, books[0]);
    ASSERT_EQ(book_two, books[1]);

    bookdb::BookDatabase<>::AuthorContainer current_authors = {"F. Scott Fitzgerald", "George Orwell"};

    ASSERT_EQ(current_authors, authors);
}

TEST(TestDB, Iterator) {

    bookdb::Book book_one = {"George Orwell", "1984", 1949, bookdb::Genre::SciFi, 4., 190};
    bookdb::Book book_two = {"F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120};

    bookdb::BookDatabase db{book_one, book_two};

    ASSERT_EQ(2, db.size());

    auto iter = db.begin();
    ASSERT_EQ(book_one, *iter);

    ++iter;
    ASSERT_EQ(book_two, *iter);

    ++iter;
    ASSERT_EQ(iter, db.end());
}

TEST(TestDB, AuthorHistogram) {

    bookdb::BookDatabase db{{"George Orwell", "1984", 1949, bookdb::Genre::SciFi, 4., 190},
                            {"George Orwell", "Animal Farm", 1945, bookdb::Genre::Fiction, 4.4, 143},
                            {"F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120}};

    auto res = bookdb::buildAuthorHistogramFlat(db);

    ASSERT_EQ(2, res.size());

    auto iter = res.begin();
    ASSERT_EQ("F. Scott Fitzgerald", iter->first);
    ASSERT_EQ(1, iter->second);

    ++iter;
    ASSERT_EQ("George Orwell", iter->first);
    ASSERT_EQ(2, iter->second);

    ++iter;
    ASSERT_EQ(res.end(), iter);
}

TEST(TestDB, AuthorHistogramWithEmptyDb) {

    bookdb::BookDatabase db;

    auto res = bookdb::buildAuthorHistogramFlat(db);

    ASSERT_TRUE(res.empty());
}

TEST(TestDB, GenreRatings) {

    bookdb::BookDatabase db{{"George Orwell", "1984", 1949, bookdb::Genre::SciFi, 4., 190},
                            {"George Orwell", "Animal Farm", 1945, bookdb::Genre::Fiction, 4.4, 143},
                            {"F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120}};

    auto res = bookdb::calculateGenreRatings(db.begin(), db.end());

    ASSERT_EQ(2, res.size());

    auto iter = res.begin();
    ASSERT_EQ(bookdb::Genre::Fiction, iter->first);
    ASSERT_EQ(4.45, iter->second);

    ++iter;
    ASSERT_EQ(bookdb::Genre::SciFi, iter->first);
    ASSERT_EQ(4, iter->second);

    ++iter;
    ASSERT_EQ(res.end(), iter);
}

TEST(TestDB, GenreRatingsWithEmptyDB) {

    bookdb::BookDatabase db;

    auto res = bookdb::calculateGenreRatings(db.begin(), db.end());

    ASSERT_TRUE(res.empty());
}

TEST(TestDB, AverageRating) {

    bookdb::BookDatabase db{{"George Orwell", "1984", 1949, bookdb::Genre::SciFi, 4., 190},
                            {"George Orwell", "Animal Farm", 1945, bookdb::Genre::Fiction, 4.4, 143},
                            {"F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120}};

    ASSERT_DOUBLE_EQ(4.3, bookdb::calculateAverageRating(db));
}

TEST(TestDB, AverageRatingWithEmptyDb) {

    bookdb::BookDatabase db;

    ASSERT_DOUBLE_EQ(0, bookdb::calculateAverageRating(db));
}

TEST(TestDB, RandomBooks) {

    bookdb::BookDatabase db{{"George Orwell", "1984", 1949, bookdb::Genre::SciFi, 4., 190},
                            {"George Orwell", "Animal Farm", 1945, bookdb::Genre::Fiction, 4.4, 143},
                            {"F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120},
                            {"Harper Lee", "To Kill a Mockingbird", 1960, bookdb::Genre::Fiction, 4.8, 156},
                            {"Jane Austen", "Pride and Prejudice", 1813, bookdb::Genre::Fiction, 4.7, 178}};

    size_t count_of_samples_books = 2;

    auto res = bookdb::sampleRandomBooks(db, count_of_samples_books);

    ASSERT_EQ(count_of_samples_books, res.size());

    for (auto &res_iter : res)
        ASSERT_NO_THROW(res_iter.get()._author);
}

TEST(TestDB, RandomBooksWithEmptyDB) {

    bookdb::BookDatabase db;

    auto res = bookdb::sampleRandomBooks(db, 0);

    ASSERT_TRUE(res.empty());
}

TEST(TestDB, RandomBooksWithInvalidParameter) {

    bookdb::BookDatabase db;

    ASSERT_THROW(bookdb::sampleRandomBooks(db, db.size() + 1), std::runtime_error);
}

TEST(TestDB, TopNBy) {

    bookdb::Book book_one = {"George Orwell", "1984", 1949, bookdb::Genre::SciFi, 4., 190};
    bookdb::Book book_two = {"George Orwell", "Animal Farm", 1945, bookdb::Genre::Fiction, 4.4, 143};
    bookdb::Book book_three = {"F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120};
    bookdb::Book book_four = {"Harper Lee", "To Kill a Mockingbird", 1960, bookdb::Genre::Fiction, 4.8, 156};
    bookdb::Book book_five = {"Jane Austen", "Pride and Prejudice", 1813, bookdb::Genre::Fiction, 4.7, 178};

    bookdb::BookDatabase db{book_one, book_two, book_three, book_four, book_five};

    size_t count_of_top_books = 2;

    auto res = bookdb::getTopNBy(db, count_of_top_books, bookdb::comp::LessByRating());

    ASSERT_EQ(count_of_top_books, res.size());

    auto res_iter = res.begin();
    ASSERT_EQ(book_four, *res_iter);

    ++res_iter;
    ASSERT_EQ(book_five, *res_iter);
}

TEST(TestDB, TopNByWithEmptyBD) {

    bookdb::BookDatabase db;

    auto res = bookdb::getTopNBy(db, 0, bookdb::comp::LessByRating());

    ASSERT_TRUE(res.empty());
}

TEST(TestDB, TopNByWithInvalidParameters) {

    bookdb::BookDatabase db;

    ASSERT_THROW(bookdb::getTopNBy(db, db.size() + 1, bookdb::comp::LessByRating()), std::runtime_error);
}

TEST(TestDB, filterBooks) {

    bookdb::Book book_one = {"George Orwell", "1984", 1949, bookdb::Genre::SciFi, 4., 190};
    bookdb::Book book_two = {"George Orwell", "Animal Farm", 1945, bookdb::Genre::Fiction, 4.4, 143};
    bookdb::Book book_three = {"F. Scott Fitzgerald", "The Great Gatsby", 1925, "Fiction", 4.5, 120};
    bookdb::Book book_four = {"Harper Lee", "To Kill a Mockingbird", 1960, bookdb::Genre::Fiction, 4.8, 156};
    bookdb::Book book_five = {"Jane Austen", "Pride and Prejudice", 1813, bookdb::Genre::Fiction, 4.7, 178};

    bookdb::BookDatabase db{book_one, book_two, book_three, book_four, book_five};

    auto res = bookdb::filterBooks(db.begin(), db.end(),
                                   bookdb::all_of(bookdb::YearBetween(1920, 1950), bookdb::RatingAbove(4)));

    ASSERT_EQ(2, res.size());

    auto res_iter = res.begin();
    ASSERT_EQ(book_two, *res_iter);

    ++res_iter;
    ASSERT_EQ(book_three, *res_iter);
}

TEST(TestDB, filterBooksWithEmptyDB) {

    bookdb::BookDatabase db;

    auto res = bookdb::filterBooks(db.begin(), db.end(), bookdb::YearBetween(1920, 1950));

    ASSERT_TRUE(res.empty());
}