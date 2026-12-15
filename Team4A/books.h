
#ifndef BOOKS_H
#define BOOKS_H

#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define BOOK_FILE "books.txt"
#define BOOK_TEXT_SIZE 50

/* ==================== Book Structure ==================== */

typedef struct {
    int id;
    char title[BOOK_TEXT_SIZE];
    char author[BOOK_TEXT_SIZE];
    int price;
} Book;

/* ==================== Global Variables ==================== */

Book bookList[MAX_BOOKS];
int bookCount = 0;

/* ==================== Safe String Copy ==================== */

void BookCopySafe(char* destination, int destinationSize,
    const char* source, const char* fallback)
{
    const char* value = source;

    if (value == NULL || value[0] == '\0') {
        value = fallback;
    }

    if (value == NULL) {
        value = "";
    }

    strncpy(destination, value, destinationSize - 1);
    destination[destinationSize - 1] = '\0';
}

/* ==================== Find Book ==================== */

int FindBookIndex(int id)
{
    for (int i = 0; i < bookCount; i++) {
        if (bookList[i].id == id) {
            return i;
        }
    }

    return -1;
}

/* ==================== Save Books ==================== */

int SaveAllBooks(void)
{
    FILE* fp = fopen(BOOK_FILE, "w");

    if (fp == NULL) {
        return 0;
    }

    for (int i = 0; i < bookCount; i++) {
        fprintf(fp, "%d|%s|%s|%d\n",
            bookList[i].id,
            bookList[i].title,
            bookList[i].author,
            bookList[i].price);
    }

    fclose(fp);
    return 1;
}

/* ==================== Load Books ==================== */

void LoadBooks(void)
{
    FILE* fp = fopen(BOOK_FILE, "r");

    bookCount = 0;

    if (fp == NULL) {
        return;
    }

    char line[256];

    while (fgets(line, sizeof(line), fp) != NULL
        && bookCount < MAX_BOOKS) {

        int id;
        int price;
        char title[BOOK_TEXT_SIZE] = "";
        char author[BOOK_TEXT_SIZE] = "";

        int result = sscanf(
            line,
            "%d|%49[^|]|%49[^|]|%d",
            &id,
            title,
            author,
            &price
        );

        if (result == 4) {

            int index = bookCount;

            bookList[index].id = id;

            BookCopySafe(
                bookList[index].title,
                sizeof(bookList[index].title),
                title,
                "無題"
            );

            BookCopySafe(
                bookList[index].author,
                sizeof(bookList[index].author),
                author,
                "不明"
            );

            bookList[index].price = price;

            bookCount++;
        }
    }

    fclose(fp);
}

/* ==================== Add Book ==================== */

int AddBookLogic(int id, const char* title,
    const char* author, int price)
{
    /* Check empty title */
    if (title == NULL || title[0] == '\0') {
        return 0;
    }

    /* Check maximum capacity */
    if (bookCount >= MAX_BOOKS) {
        return 0;
    }

    /* Check duplicate ID */
    if (FindBookIndex(id) != -1) {
        return 0;
    }

    /* Correct array index */
    int index = bookCount;

    bookList[index].id = id;

    BookCopySafe(
        bookList[index].title,
        sizeof(bookList[index].title),
        title,
        "無題"
    );

    BookCopySafe(
        bookList[index].author,
        sizeof(bookList[index].author),
        author,
        "不明"
    );

    bookList[index].price = price;

    bookCount++;

    /* Save data */
    if (!SaveAllBooks()) {
        bookCount--;
        return 0;
    }

    return 1;
}

/* ==================== Delete Book ==================== */

int DeleteBookLogic(int id)
{
    int index = FindBookIndex(id);

    if (index == -1) {
        return 0;
    }

    /* Move remaining books forward */
    for (int i = index; i < bookCount - 1; i++) {
        bookList[i] = bookList[i + 1];
    }

    bookCount--;

    SaveAllBooks();

    return 1;
}

/* ==================== Update Book ==================== */

int UpdateBookLogic(int id, const char* newTitle,
    const char* newAuthor, int newPrice)
{
    int index = FindBookIndex(id);

    if (index == -1) {
        return 0;
    }

    /* Update title */
    if (newTitle != NULL && newTitle[0] != '\0') {
        BookCopySafe(
            bookList[index].title,
            sizeof(bookList[index].title),
            newTitle,
            "無題"
        );
    }

    /*
       Update author only when new author is provided.
       Empty author will NOT overwrite existing author.
    */
    if (newAuthor != NULL && newAuthor[0] != '\0') {
        BookCopySafe(
            bookList[index].author,
            sizeof(bookList[index].author),
            newAuthor,
            "不明"
        );
    }

    /* Update price */
    bookList[index].price = newPrice;

    SaveAllBooks();

    return 1;
}

#endif
