#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BOOKS 100

struct BookInfo {
    int id;
    char title[50];
    char author[50];
    int price;
};

BookInfo bookList[MAX_BOOKS];
int bookCount = 0;

bool ContainsIgnoreCase(const char* text, const char* query) {
    if (query[0] == '\0') return true;
    char lowText[100], lowQuery[100];
    int i;
    for (i = 0; text[i] && i < 99; i++) lowText[i] = (char)tolower((unsigned char)text[i]);
    lowText[i] = '\0';
    for (i = 0; query[i] && i < 99; i++) lowQuery[i] = (char)tolower((unsigned char)query[i]);
    lowQuery[i] = '\0';
    return strstr(lowText, lowQuery) != NULL;
}

void LoadBooks() {
    bookCount = 0;
    FILE* fp = fopen("bookTitle.txt", "r");
    if (!fp) return;

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%d\n",
        &bookList[bookCount].id,
        bookList[bookCount].title,
        bookList[bookCount].author,
        &bookList[bookCount].price) == 4) {
        bookCount++;
        if (bookCount >= MAX_BOOKS) break;
    }
    fclose(fp);
}

void SaveAllBooks() {
    FILE* fp = fopen("bookTitle.txt", "w");
    if (!fp) return;
    for (int i = 0; i < bookCount; i++) {
        fprintf(fp, "%d|%s|%s|%d\n",
            bookList[i].id, bookList[i].title,
            bookList[i].author, bookList[i].price);
    }
    fclose(fp);
}

bool AddBookLogic(int id, const char* title, const char* author, int price) {
    LoadBooks();
    for (int i = 0; i < bookCount; i++) {
        if (bookList[i].id == id) return false;
    }
    if (bookCount < MAX_BOOKS && title[0] != '\0') {
        bookList[bookCount].id = id;
        strcpy(bookList[bookCount].title, title);

        if (author[0] == '\0')
            strcpy(bookList[bookCount].author, "-");
        else
            strcpy(bookList[bookCount].author, author);

        bookList[bookCount].price = price;
        bookCount++;
        SaveAllBooks();
        return true;
    }
    return false;
}

bool DeleteBookLogic(int id) {
    LoadBooks();
    int found = -1;
    for (int i = 0; i < bookCount; i++) {
        if (bookList[i].id == id) { found = i; break; }
    }
    if (found == -1) return false;

    for (int i = found; i < bookCount - 1; i++) {
        bookList[i] = bookList[i + 1];
    }
    bookCount--;
    SaveAllBooks();
    return true;
}

bool UpdateBookLogic(int id, const char* newTitle, const char* newAuthor, int newPrice) {
    LoadBooks();
    for (int i = 0; i < bookCount; i++) {
        if (bookList[i].id == id) {
            if (newTitle[0] != '\0') {
                strcpy(bookList[i].title, newTitle);
            }

            if (newAuthor[0] == '\0')
                strcpy(bookList[i].author, "-");
            else
                strcpy(bookList[i].author, newAuthor);

            bookList[i].price = newPrice;
            SaveAllBooks();
            return true;
        }
    }
    return false;
}