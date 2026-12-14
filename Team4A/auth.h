// auth.h (完全日本語版 - 認証・セッション管理)
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_USERS 100
#define AUTH_DEFAULT_DATE "2026/12/14"

// ログイン中のセッション情報
typedef struct {
    bool isLoggedIn;
    char loggedInUser[50];
    char authMsg[120];
    unsigned int authMsgColor;
    char sessionDate[20];
} AuthSession;

static AuthSession authSession = { false, "", "", 0, AUTH_DEFAULT_DATE };

/* 末尾の改行文字を削除する */
static inline void AuthTrimNewline(char* s) {
    if (!s) return;
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* 文字列に空白文字が含まれているか判定する */
static inline bool HasWhitespace(const char* s) {
    if (!s) return true;
    for (size_t i = 0; s[i] != '\0'; i++) {
        if (isspace((unsigned char)s[i])) return true;
    }
    return false;
}

/* ログイン済みかどうかを返す */
static inline bool IsUserAuthenticated(void) {
    return authSession.isLoggedIn && authSession.loggedInUser[0] != '\0';
}

/* ログイン成功時にセッション情報を設定する */
static inline void CompleteLoginSession(const char* username, unsigned int color) {
    authSession.isLoggedIn = true;
    strncpy(authSession.loggedInUser, username ? username : "", sizeof(authSession.loggedInUser) - 1);
    authSession.loggedInUser[sizeof(authSession.loggedInUser) - 1] = '\0';
    strncpy(authSession.sessionDate, AUTH_DEFAULT_DATE, sizeof(authSession.sessionDate) - 1);
    authSession.sessionDate[sizeof(authSession.sessionDate) - 1] = '\0';
    authSession.authMsgColor = color;
    snprintf(authSession.authMsg, sizeof(authSession.authMsg),
        "ログイン完了（%s・%s）", authSession.loggedInUser, authSession.sessionDate);
}

/* ログアウトしてセッションを初期化する */
static inline void LogoutSession(const char* msg, unsigned int color) {
    authSession.isLoggedIn = false;
    authSession.loggedInUser[0] = '\0';
    authSession.authMsgColor = color;
    snprintf(authSession.authMsg, sizeof(authSession.authMsg), "%s",
        (msg && msg[0] != '\0') ? msg : "ログアウトしました。");
}

/* 未ログイン状態での機能画面アクセスをブロックし、ログイン画面へ戻す */
static inline bool GuardFeatureAccess(int* currentScreen, int loginScreen, unsigned int errColor) {
    if (!IsUserAuthenticated()) {
        if (currentScreen) *currentScreen = loginScreen;
        LogoutSession("ログインが必要です。", errColor);
        return false;
    }
    return true;
}

/* users.txt と照合してユーザー認証を行う */
static inline bool AuthenticateUser(const char* username, const char* password) {
    if (!username || !password || username[0] == '\0' || password[0] == '\0') {
        return false;
    }
    FILE* fp = fopen("users.txt", "r");
    if (!fp) return false;

    char line[160];
    while (fgets(line, sizeof(line), fp) != NULL) {
        AuthTrimNewline(line);
        if (line[0] == '\0') continue;

        char fileUser[50] = "";
        char filePass[50] = "";
        if (sscanf(line, "%49[^|]|%49[^\n]", fileUser, filePass) == 2) {
            if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
                fclose(fp);
                return true;
            }
        }
    }
    fclose(fp);
    return false;
}

/* 新規アカウントを検証して users.txt に追記する（戻り値: 1=成功, 0=空欄, -1=重複, -2=不一致, -3=空白または4文字未満） */
static inline int RegisterUserAccount(const char* username, const char* password, const char* confirmPass) {
    if (!username || !password || !confirmPass ||
        username[0] == '\0' || password[0] == '\0' || confirmPass[0] == '\0') {
        return 0;
    }
    if (HasWhitespace(username) || HasWhitespace(password) || strlen(password) < 4) {
        return -3;
    }
    if (strcmp(password, confirmPass) != 0) {
        return -2;
    }

    FILE* fpRead = fopen("users.txt", "r");
    if (fpRead) {
        char line[160];
        while (fgets(line, sizeof(line), fpRead) != NULL) {
            AuthTrimNewline(line);
            if (line[0] == '\0') continue;

            char fileUser[50] = "";
            if (sscanf(line, "%49[^|]|", fileUser) == 1) {
                if (strcmp(username, fileUser) == 0) {
                    fclose(fpRead);
                    return -1;
                }
            }
        }
        fclose(fpRead);
    }

    FILE* fpWrite = fopen("users.txt", "a");
    if (!fpWrite) return 0;
    fprintf(fpWrite, "%s|%s\n", username, password);
    fclose(fpWrite);
    return 1;
}