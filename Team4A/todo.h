// todo.h (完全日本語版 - やることリスト管理)
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// 登録できる最大タスク数
#define MAX_TODOS 100

// 本日の日付（YYYY/MM/DD）
#define DEFAULT_TODO_DATE "2026/12/14"

// タスク1件分のデータ構造
typedef struct {
    int id;          // タスクID
    char title[50];  // タスク名
    char note[80];   // メモ
    char date[20];   // 登録日（YYYY/MM/DD）
} TodoInfo;

static TodoInfo todoList[MAX_TODOS];
static int todoCount = 0;

/* -------------------------------------------------------------------------
 * 関数名: TodoTrimNewline
 * 処理内容: ファイルから読み込んだ文字列の末尾にある改行（\n, \r）を削除する
 * ------------------------------------------------------------------------- */
static inline void TodoTrimNewline(char* s) {
    if (!s) return;
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* -------------------------------------------------------------------------
 * 関数名: TodoCopySafe
 * 処理内容: バッファオーバーフローを防ぎつつ文字列をコピーする。
 *           元文字列が空またはNULLの場合は代替文字列（fallback）を使う。
 * ------------------------------------------------------------------------- */
static inline void TodoCopySafe(char* dst, size_t dstSize, const char* src, const char* fallback) {
    if (!dst || dstSize == 0) return;
    const char* useStr = (src && src[0] != '\0') ? src : (fallback ? fallback : "なし");
    strncpy(dst, useStr, dstSize - 1);
    dst[dstSize - 1] = '\0';
}

/* -------------------------------------------------------------------------
 * 関数名: LoadTodos
 * 処理内容: todo.txt からタスク一覧を読み込む（形式: ID|件名|メモ|日付）
 * ------------------------------------------------------------------------- */
static inline void LoadTodos(void) {
    todoCount = 0;
    FILE* fp = fopen("todo.txt", "r");
    if (!fp) return;

    char line[256];
    while (todoCount < MAX_TODOS && fgets(line, sizeof(line), fp) != NULL) {
        TodoTrimNewline(line);
        if (line[0] == '\0') continue; // 空行はスキップ

        int id = 0;
        char title[50] = "";
        char note[80] = "";
        char date[20] = "";

        int fields = sscanf(line, "%d|%49[^|]|%79[^|]|%19[^\n]", &id, title, note, date);
        if (fields >= 3) {
            todoList[todoCount].id = id;
            TodoCopySafe(todoList[todoCount].title, sizeof(todoList[todoCount].title), title, "なし");
            TodoCopySafe(todoList[todoCount].note, sizeof(todoList[todoCount].note), note, "なし");
            TodoCopySafe(todoList[todoCount].date, sizeof(todoList[todoCount].date),
                (fields >= 4) ? date : DEFAULT_TODO_DATE, DEFAULT_TODO_DATE);
            todoCount++;
        }
    }
    fclose(fp);
}

/* -------------------------------------------------------------------------
 * 関数名: SaveAllTodos
 * 処理内容: 現在のタスク一覧を todo.txt に保存する
 * ------------------------------------------------------------------------- */
static inline void SaveAllTodos(void) {
    FILE* fp = fopen("todo.txt", "w");
    if (!fp) return;

    for (int i = 0; i < todoCount; i++) {
        TodoCopySafe(todoList[i].title, sizeof(todoList[i].title), todoList[i].title, "なし");
        TodoCopySafe(todoList[i].note, sizeof(todoList[i].note), todoList[i].note, "なし");
        TodoCopySafe(todoList[i].date, sizeof(todoList[i].date), todoList[i].date, DEFAULT_TODO_DATE);
        fprintf(fp, "%d|%s|%s|%s\n",
            todoList[i].id,
            todoList[i].title,
            todoList[i].note,
            todoList[i].date);
    }
    fclose(fp);
}

/* -------------------------------------------------------------------------
 * 関数名: AddTodoLogic
 * 処理内容: 重複IDでなく件名が空でなければ、本日の日付（2026/12/14）を
 *           自動で付与して新規タスクを追加する（ユーザーに日付入力は求めない）
 * ------------------------------------------------------------------------- */
static inline bool AddTodoLogic(int id, const char* title, const char* note, const char* date) {
    LoadTodos();
    for (int i = 0; i < todoCount; i++) {
        if (todoList[i].id == id) return false; // 同じIDは登録不可
    }
    if (todoCount < MAX_TODOS && title && title[0] != '\0') {
        todoList[todoCount].id = id;
        TodoCopySafe(todoList[todoCount].title, sizeof(todoList[todoCount].title), title, "なし");
        TodoCopySafe(todoList[todoCount].note, sizeof(todoList[todoCount].note), note, "なし");
        TodoCopySafe(todoList[todoCount].date, sizeof(todoList[todoCount].date), date, DEFAULT_TODO_DATE);
        todoCount++;
        SaveAllTodos();
        return true;
    }
    return false;
}

/* -------------------------------------------------------------------------
 * 関数名: DeleteTodoLogic
 * 処理内容: 指定されたIDのタスクを削除し、後ろの要素を前に詰めて保存する
 * ------------------------------------------------------------------------- */
static inline bool DeleteTodoLogic(int id) {
    LoadTodos();
    int found = -1;
    for (int i = 0; i < todoCount; i++) {
        if (todoList[i].id == id) {
            found = i;
            break;
        }
    }
    if (found == -1) return false;

    for (int i = found; i < todoCount - 1; i++) {
        todoList[i] = todoList[i + 1];
    }
    todoCount--;
    SaveAllTodos();
    return true;
}

/* -------------------------------------------------------------------------
 * 関数名: UpdateTodoLogic
 * 処理内容: 指定されたIDのタスクの件名・メモを更新する。
 *           newDate がNULLまたは空文字の場合は、元の登録日をそのまま維持する。
 * ------------------------------------------------------------------------- */
static inline bool UpdateTodoLogic(int id, const char* newTitle, const char* newNote, const char* newDate) {
    LoadTodos();
    for (int i = 0; i < todoCount; i++) {
        if (todoList[i].id == id) {
            if (newTitle && newTitle[0] != '\0') {
                TodoCopySafe(todoList[i].title, sizeof(todoList[i].title), newTitle, "なし");
            }
            TodoCopySafe(todoList[i].note, sizeof(todoList[i].note), newNote, "なし");
            // 新しい日付が指定された場合のみ上書きし、それ以外は元の登録日を残す
            if (newDate && newDate[0] != '\0') {
                TodoCopySafe(todoList[i].date, sizeof(todoList[i].date), newDate, DEFAULT_TODO_DATE);
            }
            SaveAllTodos();
            return true;
        }
    }
    return false;
}