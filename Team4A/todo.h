#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAX_TODOS 100

struct TodoInfo {
    int id;
    char title[50];
    char note[80];
};

TodoInfo todoList[MAX_TODOS];
int todoCount = 0;

void LoadTodos() {
    todoCount = 0;
    FILE* fp = fopen("todo.txt", "r");
    if (!fp) return;
    while (fscanf(fp, "%d|%49[^|]|%79[^\n]\n",
        &todoList[todoCount].id,
        todoList[todoCount].title,
        todoList[todoCount].note) == 3) {
        todoCount++;
        if (todoCount >= MAX_TODOS) break;
    }
    fclose(fp);
}

void SaveAllTodos() {
    FILE* fp = fopen("todo.txt", "w");
    if (!fp) return;
    for (int i = 0; i < todoCount; i++) {
        fprintf(fp, "%d|%s|%s\n", todoList[i].id, todoList[i].title, todoList[i].note);
    }
    fclose(fp);
}

bool AddTodoLogic(int id, const char* title, const char* note) {
    LoadTodos();
    for (int i = 0; i < todoCount; i++) {
        if (todoList[i].id == id) return false;
    }
    if (todoCount < MAX_TODOS && title[0] != '\0') {
        todoList[todoCount].id = id;
        strcpy(todoList[todoCount].title, title);
        if (note[0] == '\0')
            strcpy(todoList[todoCount].note, "-");
        else
            strcpy(todoList[todoCount].note, note);
        todoCount++;
        SaveAllTodos();
        return true;
    }
    return false;
}

bool DeleteTodoLogic(int id) {
    LoadTodos();
    int found = -1;
    for (int i = 0; i < todoCount; i++) {
        if (todoList[i].id == id) { found = i; break; }
    }
    if (found == -1) return false;
    for (int i = found; i < todoCount - 1; i++) {
        todoList[i] = todoList[i + 1];
    }
    todoCount--;
    SaveAllTodos();
    return true;
}

bool UpdateTodoLogic(int id, const char* newTitle, const char* newNote) {
    LoadTodos();
    for (int i = 0; i < todoCount; i++) {
        if (todoList[i].id == id) {
            if (newTitle[0] != '\0') strcpy(todoList[i].title, newTitle);
            if (newNote[0] == '\0')
                strcpy(todoList[i].note, "-");
            else
                strcpy(todoList[i].note, newNote);
            SaveAllTodos();
            return true;
        }
    }
    return false;
}