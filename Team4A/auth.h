#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAX_USERS 100

struct UserAccount {
    char username[50];
    char password[50];
};

bool HasSpace(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ') return true;
    }
    return false;
}

// Return: 1 = အောင်မြင်, 0 = ကွက်လပ်ဖြစ်နေ, -1 = Username ရှိပြီးသား, -2 = Password မတူ, -3 = Space ပါ/တိုလွန်း
int RegisterUserAccount(const char* username, const char* password, const char* confirmPass) {
    if (username[0] == '\0' || password[0] == '\0' || confirmPass[0] == '\0') {
        return 0;
    }

    if (HasSpace(username) || HasSpace(password) || strlen(password) < 4) {
        return -3;
    }

    if (strcmp(password, confirmPass) != 0) {
        return -2;
    }

    FILE* fp = fopen("users.txt", "r");
    if (fp != NULL) {
        char fUser[50], fPass[50];
        while (fscanf(fp, "%49[^|]|%49[^\n]\n", fUser, fPass) == 2) {
            if (strcmp(fUser, username) == 0) {
                fclose(fp);
                return -1;
            }
        }
        fclose(fp);
    }

    fp = fopen("users.txt", "a");
    if (fp == NULL) return 0;

    fprintf(fp, "%s|%s\n", username, password);
    fclose(fp);
    return 1;
}

bool AuthenticateUser(const char* username, const char* password) {
    if (username[0] == '\0' || password[0] == '\0') {
        return false;
    }

    FILE* fp = fopen("users.txt", "r");
    if (fp == NULL) {
        return false;
    }

    char fUser[50], fPass[50];
    while (fscanf(fp, "%49[^|]|%49[^\n]\n", fUser, fPass) == 2) {
        if (strcmp(fUser, username) == 0 && strcmp(fPass, password) == 0) {
            fclose(fp);
            return true;
        }
    }

    fclose(fp);
    return false;
}