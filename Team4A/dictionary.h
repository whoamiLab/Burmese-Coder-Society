// dictionary.h (完全日本語版 - 単語帳・お気に入り管理)
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_DICT_WORDS 200
#define DICT_UPDATED_DATE "2026/12/14"

// 単語1件分のデータ構造
typedef struct {
    char word[50];        // 単語
    char definition[100]; // 意味・説明
    bool isFavorite;      // お気に入りフラグ
} DictEntry;

static DictEntry dictData[MAX_DICT_WORDS];
static int dictCount = 0;

/* 末尾の改行文字を削除する */
static inline void DictTrimNewline(char* s) {
    if (!s) return;
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* 大文字・小文字を区別せずに単語の部分一致検索を行う */
static inline bool DictContainsIgnoreCase(const char* word, const char* query) {
    if (!query || query[0] == '\0') return true;
    if (!word) return false;

    size_t wLen = strlen(word);
    size_t qLen = strlen(query);
    if (qLen > wLen) return false;

    for (size_t i = 0; i <= wLen - qLen; i++) {
        bool ok = true;
        for (size_t j = 0; j < qLen; j++) {
            if (tolower((unsigned char)word[i + j]) != tolower((unsigned char)query[j])) {
                ok = false;
                break;
            }
        }
        if (ok) return true;
    }
    return false;
}

/* 空文字でなく、数字を含まない有効な単語か検証する */
static inline bool IsValidWordText(const char* w) {
    if (!w || w[0] == '\0') return false;
    for (size_t i = 0; w[i] != '\0'; i++) {
        if (isdigit((unsigned char)w[i])) return false;
    }
    return true;
}

/* 単語帳データを dictionary.txt に保存する */
static inline void SaveDictionaryFile(void) {
    FILE* fp = fopen("dictionary.txt", "w");
    if (!fp) return;

    for (int i = 0; i < dictCount; i++) {
        fprintf(fp, "%s|%s|%d\n",
            dictData[i].word,
            dictData[i].definition,
            dictData[i].isFavorite ? 1 : 0);
    }
    fclose(fp);
}

/* dictionary.txt から単語帳データを読み込む */
static inline void LoadDictionaryFile(void) {
    dictCount = 0;
    FILE* fp = fopen("dictionary.txt", "r");
    if (!fp) return;

    char line[256];
    while (dictCount < MAX_DICT_WORDS && fgets(line, sizeof(line), fp) != NULL) {
        DictTrimNewline(line);
        if (line[0] == '\0') continue;

        char w[50] = "";
        char def[100] = "";
        int fav = 0;

        int fields = sscanf(line, "%49[^|]|%99[^|]|%d", w, def, &fav);
        if (fields >= 2 && w[0] != '\0') {
            strncpy(dictData[dictCount].word, w, sizeof(dictData[dictCount].word) - 1);
            dictData[dictCount].word[sizeof(dictData[dictCount].word) - 1] = '\0';

            strncpy(dictData[dictCount].definition, def, sizeof(dictData[dictCount].definition) - 1);
            dictData[dictCount].definition[sizeof(dictData[dictCount].definition) - 1] = '\0';

            dictData[dictCount].isFavorite = (fields >= 3 && fav != 0);
            dictCount++;
        }
    }
    fclose(fp);
}

/* 単語のインデックスを検索する（見つからない場合は -1） */
static inline int FindWordIndex(const char* targetWord) {
    if (!targetWord || targetWord[0] == '\0') return -1;
    for (int i = 0; i < dictCount; i++) {
        size_t lenA = strlen(dictData[i].word);
        size_t lenB = strlen(targetWord);
        if (lenA != lenB) continue;

        bool same = true;
        for (size_t k = 0; k < lenA; k++) {
            if (tolower((unsigned char)dictData[i].word[k]) !=
                tolower((unsigned char)targetWord[k])) {
                same = false;
                break;
            }
        }
        if (same) return i;
    }
    return -1;
}

/* 新しい単語と意味を追加して保存する */
static inline bool AddWordEntry(const char* word, const char* definition) {
    if (!IsValidWordText(word)) return false;
    if (!definition || definition[0] == '\0') return false;
    if (dictCount >= MAX_DICT_WORDS) return false;
    if (FindWordIndex(word) != -1) return false;

    strncpy(dictData[dictCount].word, word, sizeof(dictData[dictCount].word) - 1);
    dictData[dictCount].word[sizeof(dictData[dictCount].word) - 1] = '\0';

    strncpy(dictData[dictCount].definition, definition, sizeof(dictData[dictCount].definition) - 1);
    dictData[dictCount].definition[sizeof(dictData[dictCount].definition) - 1] = '\0';

    dictData[dictCount].isFavorite = false;
    dictCount++;
    SaveDictionaryFile();
    return true;
}

/* 既存単語の意味を更新して保存する */
static inline bool UpdateWordDefinition(const char* word, const char* newDefinition) {
    if (!newDefinition || newDefinition[0] == '\0') return false;
    int idx = FindWordIndex(word);
    if (idx == -1) return false;

    strncpy(dictData[idx].definition, newDefinition, sizeof(dictData[idx].definition) - 1);
    dictData[idx].definition[sizeof(dictData[idx].definition) - 1] = '\0';
    SaveDictionaryFile();
    return true;
}

/* 単語を削除して保存する */
static inline bool DeleteWordEntry(const char* word) {
    int idx = FindWordIndex(word);
    if (idx == -1) return false;

    for (int i = idx; i < dictCount - 1; i++) {
        dictData[i] = dictData[i + 1];
    }
    dictCount--;
    SaveDictionaryFile();
    return true;
}

/* 単語のお気に入り状態を切り替えて保存する */
static inline bool ToggleFavoriteDictWord(const char* word, bool favoriteState) {
    int idx = FindWordIndex(word);
    if (idx == -1) return false;

    dictData[idx].isFavorite = favoriteState;
    SaveDictionaryFile();
    return true;
}