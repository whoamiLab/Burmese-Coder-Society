// books.h (完全日本語版 - 蔵書管理)
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_BOOKS 100
#define BOOKS_RECORD_DATE "2026/12/14"

// 書籍データ構造体（価格は円単位）
typedef struct {
    int id;          // 書籍ID
    char title[50];  // 書名
    char author[50]; // 著者名
    int price;       // 価格（円）
} BookInfo;

static BookInfo bookList[MAX_BOOKS];
static int bookCount = 0;

/* 末尾の改行文字を削除する */
static inline void BookTrimNewline(char* s) {
    if (!s) return;
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* 安全に文字列をコピーする（空の場合は代替文字を使用） */
static inline void BookCopySafe(char* dst, size_t dstSize, const char* src, const char* fallback) {
    if (!dst || dstSize == 0) return;
    const char* useStr = (src && src[0] != '\0') ? src : (fallback ? fallback : "不明");
    strncpy(dst, useStr, dstSize - 1);
    dst[dstSize - 1] = '\0';
}

/* 大文字・小文字を区別せずに部分一致検索を行う */
static inline bool ContainsIgnoreCase(const char* text, const char* query) {
    if (!query || query[0] == '\0') return true;
    if (!text) return false;

    size_t textLen = strlen(text);
    size_t qLen = strlen(query);
    if (qLen > textLen) return false;

    for (size_t i = 0; i <= textLen - qLen; i++) {
        bool match = true;
        for (size_t j = 0; j < qLen; j++) {
            char a = (char)tolower((unsigned char)text[i + j]);
            char b = (char)tolower((unsigned char)query[j]);
            if (a != b) {
                match = false;
                break;
            }
        }
        if (match) return true;
    }
    return false;
}

/* books.txt から書籍一覧を読み込む */
static inline void LoadBooks(void) {
    bookCount = 0;
    FILE* fp = fopen("books.txt", "r");
    if (!fp) return;

    char line[256];
    while (bookCount < MAX_BOOKS && fgets(line, sizeof(line), fp) != NULL) {
        BookTrimNewline(line);
        if (line[0] == '\0') continue;

        int id = 0;
        char title[50] = "";
        char author[50] = "";
        int price = 0;

        if (sscanf(line, "%d|%49[^|]|%49[^|]|%d", &id, title, author, &price) == 4) {
            bookList[bookCount].id = id;
            BookCopySafe(bookList[bookCount].title, sizeof(bookList[bookCount].title), title, "不明");
            BookCopySafe(bookList[bookCount].author, sizeof(bookList[bookCount].author), author, "不明");
            bookList[bookCount].price = (price < 0) ? 0 : price;
            bookCount++;
        }
    }
    fclose(fp);
}

/* 現在の書籍一覧を books.txt に保存する */
static inline void SaveAllBooks(void) {
    FILE* fp = fopen("books.txt", "w");
    if (!fp) return;

    for (int i = 0; i < bookCount; i++) {
        BookCopySafe(bookList[i].title, sizeof(bookList[i].title), bookList[i].title, "不明");
        BookCopySafe(bookList[i].author, sizeof(bookList[i].author), bookList[i].author, "不明");
        fprintf(fp, "%d|%s|%s|%d\n",
            bookList[i].id,
            bookList[i].title,
            bookList[i].author,
            bookList[i].price);
    }
    fclose(fp);
}

/* 新しい書籍を追加して保存する */
static inline bool AddBookLogic(int id, const char* title, const char* author, int price) {
    LoadBooks();
    for (int i = 0; i < bookCount; i++) {
        if (bookList[i].id == id) return false;
    }
    if (bookCount < MAX_BOOKS && title && title[0] != '\0') {
        bookList[bookCount].id = id;
        BookCopySafe(bookList[bookCount].title, sizeof(bookList[bookCount].title), title, "不明");
        BookCopySafe(bookList[id].author, sizeof(bookList[bookCount].author), author, "不明");
        bookList[bookCount].price = (price < 0) ? 0 : price;
        bookCount++;
        SaveAllBooks();
        return true;
    }
    return false;
}

/* 指定IDの書籍を削除して保存する */
static inline bool DeleteBookLogic(int id) {
    LoadBooks();
    int found = -1;
    for (int i = 0; i < bookCount; i++) {
        if (bookList[i].id == id) {
            found = i;
            break;
        }
    }
    if (found == -1) return false;

    for (int i = found; i < bookCount - 1; i++) {
        bookList[i] = bookList[i + 1];
    }
    bookCount--;
    SaveAllBooks();
    return true;
}

/* 指定IDの書籍情報を更新して保存する */
static inline bool UpdateBookLogic(int id, const char* newTitle, const char* newAuthor, int newPrice) {
    LoadBooks();
    for (int i = 0; i < bookCount; i++) {
        if (bookList[i].id == id) {
            if (newTitle && newTitle[0] != '\0') {
                BookCopySafe(bookList[i].title, sizeof(bookList[i].title), newTitle, "不明");
            }
            BookCopySafe(bookList[i].author, sizeof(bookList[i].author), newAuthor, "不明");
            bookList[i].price = (newPrice < 0) ? 0 : newPrice;
            SaveAllBooks();
            return true;
        }
    }
    return false;
}