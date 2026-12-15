// main.cpp (完全日本語版 - 学生管理システム)
#define _CRT_SECURE_NO_WARNINGS
#include "DxLib.h"
#include "auth.h"
#include "books.h"
#include "todo.h"
#include "gpa.h"
#include "dictionary.h"
#include <stdio.h>
#include <string.h>

/* 学生管理システム - 日本語版（本日: 2026/12/14） */

#define SCREEN_W 1280
#define SCREEN_H 720

// 画面遷移用の列挙型
enum Screen {
    HOME,
    TODO,
    BOOKS,
    GPA,
    DICTIONARY,
    LOGIN,
    REGISTER
};

// サイドバーのメニュー項目構造体
typedef struct {
    int x, y, w, h;
    const char* text;
    unsigned int color;
    int screen;
} MenuItem;

// 画面全体のカラーパレット
static unsigned int C_BG, C_PANEL, C_CARD, C_BORDER, C_WHITE, C_MUTED;
static unsigned int C_BLUE, C_GREEN, C_ORANGE, C_PURPLE, C_RED, C_CYAN, C_YELLOW;

/* -------------------------------------------------------------------------
 * 関数名: InitPalette
 * 処理内容: ダークネイビー基調のUIカラーを初期化する（DxLib_Init後に呼ぶ）
 * ------------------------------------------------------------------------- */
static void InitPalette(void) {
    C_BG = GetColor(8, 17, 42);
    C_PANEL = GetColor(15, 31, 66);
    C_CARD = GetColor(20, 40, 82);
    C_BORDER = GetColor(40, 75, 135);
    C_WHITE = GetColor(240, 245, 255);
    C_MUTED = GetColor(155, 177, 210);
    C_BLUE = GetColor(20, 110, 245);
    C_GREEN = GetColor(0, 190, 135);
    C_ORANGE = GetColor(245, 155, 40);
    C_PURPLE = GetColor(155, 80, 240);
    C_RED = GetColor(235, 65, 85);
    C_CYAN = GetColor(0, 200, 210);
    C_YELLOW = GetColor(250, 205, 50);
}

// 検索条件・選択中の単語・ステータス表示用グローバル変数
char bookSearchQuery[50] = "";
char todoSearchQuery[50] = "";
char dictSearchQuery[50] = "";
int selectedDictIndex = 0;
char statusMsg[120] = "準備完了（2026/12/14）";

// ログイン・新規登録フォームの入力バッファ
char inputUser[50] = "";
char inputPass[50] = "";
char inputConfirmPass[50] = "";

/* ==================== 入力補助関数 ==================== */

/* Enterキーが押し続けられている間待機し、次の画面へ誤って確定しないようにする */
void ClearDxKeyBuffer(void) {
    ClearInputCharBuf();
    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_RETURN) != 0) {
        WaitTimer(10);
    }
}

/* 左クリックが離されるまで待機する */
void WaitMouseRelease(void) {
    while (ProcessMessage() == 0 && (GetMouseInput() & MOUSE_INPUT_LEFT) != 0) {
        WaitTimer(10);
    }
}

/* 座標 (mx, my) が矩形 (x, y, w, h) の内側にあるか判定する */
bool IsInside(int mx, int my, int x, int y, int w, int h)
{
    return mx >= x && mx <= x + w &&
        my >= y && my <= y + h;
}

/* 入力中の文字列の末尾に点滅カーソルを描画する */
static void DrawInputCursor(int x, int y, const char* text)
{
    if (text == NULL) return;

    // 約500ミリ秒ごとに表示・非表示を切り替える
    if ((GetNowCount() / 500) % 2 == 0) {
        int textWidth = GetDrawStringWidth(text, (int)strlen(text));
        int cursorX = x + textWidth;
        DrawLine(cursorX, y, cursorX, y + 22, C_CYAN);
    }
}

static int gActiveAuthScreen = LOGIN;
static int gActiveAuthField = 0;

void DrawHeader(void);
void DrawAuthScreen(int screen, int activeField);

/* 認証画面の入力中に画面を再描画するコールバック */
static void RedrawAuthCallback(int activeField) {
    ClearDrawScreen();
    DrawBox(0, 0, SCREEN_W, SCREEN_H, C_BG, TRUE);
    DrawHeader();
    DrawAuthScreen(gActiveAuthScreen, activeField);
    ScreenFlip();
}

/* -------------------------------------------------------------------------
 * 関数名: ReadLineDx
 * 処理内容: ログイン・登録画面の入力欄で文字入力・バックスペース・Enter確定・
 *           枠外クリック／ESCキャンセルを処理する
 * ------------------------------------------------------------------------- */
void ReadLineDx(char* buffer, int maxLen, bool masked,
    void (*redrawFn)(int), int redrawArg,
    int focusX, int focusY, int focusW, int focusH,
    bool* outCancelled)
{
    (void)masked;
    if (outCancelled) *outCancelled = false;

    int len = (int)strlen(buffer);
    if (len >= maxLen) {
        len = maxLen - 1;
        buffer[len] = '\0';
    }

    ClearInputCharBuf();
    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_RETURN) != 0) {
        WaitTimer(10);
    }

    int prevMouseLeft = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;
    int prevBackspace = 0;

    while (ProcessMessage() == 0) {
        int mx, my;
        GetMousePoint(&mx, &my);
        int nowMouseLeft = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;
        bool mouseClicked = nowMouseLeft && !prevMouseLeft;
        prevMouseLeft = nowMouseLeft;

        // 入力枠の外をクリックしたらキャンセル扱いにして戻る
        if (mouseClicked && !IsInside(mx, my, focusX, focusY, focusW, focusH)) {
            WaitMouseRelease();
            ClearInputCharBuf();
            if (outCancelled) *outCancelled = true;
            return;
        }

        char ch = GetInputChar(TRUE);
        while (ch != 0) {
            if (ch == '\r' || ch == '\n') {
                buffer[len] = '\0';
                ClearDxKeyBuffer();
                return;
            }
            else if (ch == '\b') {
                if (len > 0) {
                    len--;
                    buffer[len] = '\0';
                }
            }
            else if ((unsigned char)ch >= 32) {
                if (len < maxLen) {
                    buffer[len++] = ch;
                    buffer[len] = '\0';
                }
            }
            ch = GetInputChar(TRUE);
        }

        int nowBackspace = CheckHitKey(KEY_INPUT_BACK) != 0;
        if (nowBackspace && !prevBackspace && len > 0) {
            len--;
            buffer[len] = '\0';
        }
        prevBackspace = nowBackspace;

        if (CheckHitKey(KEY_INPUT_RETURN) != 0) {
            buffer[len] = '\0';
            ClearDxKeyBuffer();
            return;
        }

        if (CheckHitKey(KEY_INPUT_ESCAPE) != 0) {
            ClearInputCharBuf();
            if (outCancelled) *outCancelled = true;
            return;
        }

        if (redrawFn != NULL) {
            redrawFn(redrawArg);
        }
        WaitTimer(16);
    }
}

/* -------------------------------------------------------------------------
 * 関数名: InputTextDx
 * 処理内容: 中央に文字入力ダイアログを表示する（Enterで確定、枠外/ESCで取消）
 * ------------------------------------------------------------------------- */
bool InputTextDx(const char* prompt, char* buffer, int maxLen) {
    buffer[0] = '\0';
    ClearInputCharBuf();
    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_RETURN) != 0) {
        WaitTimer(10);
    }

    int prevMouseLeft = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;
    int boxX = 390, boxY = 290, boxW = 500, boxH = 120;

    while (ProcessMessage() == 0) {
        int mx, my;
        GetMousePoint(&mx, &my);
        int nowMouseLeft = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;
        bool mouseClicked = nowMouseLeft && !prevMouseLeft;
        prevMouseLeft = nowMouseLeft;

        if (mouseClicked && !IsInside(mx, my, boxX, boxY, boxW, boxH)) {
            WaitMouseRelease();
            ClearInputCharBuf();
            buffer[0] = '\0';
            return false;
        }

        char ch = GetInputChar(TRUE);
        int len = (int)strlen(buffer);
        while (ch != 0) {
            if (ch == '\r' || ch == '\n') {
                buffer[len] = '\0';
                ClearDxKeyBuffer();
                return true;
            }
            else if (ch == '\b') {
                if (len > 0) {
                    len--;
                    buffer[len] = '\0';
                }
            }
            else if ((unsigned char)ch >= 32 && len < maxLen) {
                buffer[len++] = ch;
                buffer[len] = '\0';
            }
            ch = GetInputChar(TRUE);
        }

        if (CheckHitKey(KEY_INPUT_RETURN) != 0) {
            ClearDxKeyBuffer();
            return true;
        }

        if (CheckHitKey(KEY_INPUT_ESCAPE) != 0) {
            ClearInputCharBuf();
            buffer[0] = '\0';
            return false;
        }

        ClearDrawScreen();
        DrawBox(0, 0, SCREEN_W, SCREEN_H, C_BG, TRUE);
        DrawHeader();
        DrawBox(boxX, boxY, boxX + boxW, boxY + boxH, GetColor(10, 20, 45), TRUE);
        DrawBox(boxX, boxY, boxX + boxW, boxY + boxH, C_CYAN, FALSE);
        DrawString(boxX + 20, boxY + 18, prompt, C_WHITE);
        DrawBox(boxX + 20, boxY + 50, boxX + 480, boxY + 84, C_CARD, TRUE);
        DrawString(boxX + 30, boxY + 59, buffer, C_WHITE);
        DrawInputCursor(boxX + 30, boxY + 59, buffer);
        DrawString(boxX + 20, boxY + 92, "Enter: 確定  |  枠外クリックまたはESC: キャンセル", C_MUTED);
        ScreenFlip();
        WaitTimer(16);
    }
    return false;
}

/* -------------------------------------------------------------------------
 * 関数名: InputNumberDx
 * 処理内容: [minVal, maxVal] の範囲で数値入力ダイアログを表示する
 * ------------------------------------------------------------------------- */
bool InputNumberDx(const char* prompt, int minVal, int maxVal, int* outVal) {
    char numBuf[32] = "";
    ClearInputCharBuf();
    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_RETURN) != 0) {
        WaitTimer(10);
    }

    int prevMouseLeft = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;
    int boxX = 390, boxY = 290, boxW = 500, boxH = 120;

    while (ProcessMessage() == 0) {
        int mx, my;
        GetMousePoint(&mx, &my);
        int nowMouseLeft = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;
        bool mouseClicked = nowMouseLeft && !prevMouseLeft;
        prevMouseLeft = nowMouseLeft;

        if (mouseClicked && !IsInside(mx, my, boxX, boxY, boxW, boxH)) {
            WaitMouseRelease();
            ClearInputCharBuf();
            return false;
        }

        char ch = GetInputChar(TRUE);
        int len = (int)strlen(numBuf);
        while (ch != 0) {
            if (ch == '\r' || ch == '\n') {
                ClearDxKeyBuffer();
                int val = (len > 0) ? atoi(numBuf) : minVal;
                if (val < minVal) val = minVal;
                if (val > maxVal) val = maxVal;
                if (outVal) *outVal = val;
                return true;
            }
            else if (ch == '\b') {
                if (len > 0) {
                    len--;
                    numBuf[len] = '\0';
                }
            }
            else if (ch >= '0' && ch <= '9' && len < 15) {
                numBuf[len++] = ch;
                numBuf[len] = '\0';
            }
            ch = GetInputChar(TRUE);
        }

        if (CheckHitKey(KEY_INPUT_RETURN) != 0) {
            ClearDxKeyBuffer();
            int val = (len > 0) ? atoi(numBuf) : minVal;
            if (val < minVal) val = minVal;
            if (val > maxVal) val = maxVal;
            if (outVal) *outVal = val;
            return true;
        }

        if (CheckHitKey(KEY_INPUT_ESCAPE) != 0) {
            ClearInputCharBuf();
            return false;
        }

        ClearDrawScreen();
        DrawBox(0, 0, SCREEN_W, SCREEN_H, C_BG, TRUE);
        DrawHeader();
        DrawBox(boxX, boxY, boxX + boxW, boxY + boxH, GetColor(10, 20, 45), TRUE);
        DrawBox(boxX, boxY, boxX + boxW, boxY + boxH, C_CYAN, FALSE);
        DrawString(boxX + 20, boxY + 18, prompt, C_WHITE);
        DrawBox(boxX + 20, boxY + 50, boxX + 480, boxY + 84, C_CARD, TRUE);
        DrawString(boxX + 30, boxY + 59, numBuf, C_WHITE);
        DrawInputCursor(boxX + 30, boxY + 59, numBuf);
        DrawString(boxX + 20, boxY + 92, "Enter: 確定  |  枠外クリックまたはESC: キャンセル", C_MUTED);
        ScreenFlip();
        WaitTimer(16);
    }
    return false;
}

/* ==================== 画面描画補助関数 ==================== */

void DrawPanel(int x, int y, int w, int h, unsigned int color)
{
    DrawBox(x, y, x + w, y + h, color, TRUE);
    DrawBox(x, y, x + w, y + h, C_BORDER, FALSE);
}

void DrawButton(int x, int y, int w, int h,
    const char* text, unsigned int color)
{
    DrawPanel(x, y, w, h, color);
    DrawString(x + 14, y + (h - 18) / 2,
        text, C_WHITE);
}

int Clicked(int mx, int my, int mousePressed,
    int x, int y, int w, int h)
{
    return mousePressed && IsInside(mx, my, x, y, w, h);
}

/* 上部ヘッダーバーを描画する */
void DrawHeader(void)
{
    DrawBox(0, 0, SCREEN_W, 58, GetColor(13, 36, 79), TRUE);
    DrawString(24, 19, "学生管理システム", C_WHITE);

    if (IsUserAuthenticated()) {
        char userBanner[140];
        sprintf(userBanner, "利用中: %s  |  本日: %s", authSession.loggedInUser, authSession.sessionDate);
        DrawString(830, 19, userBanner, C_CYAN);
    }
    else {
        DrawString(830, 19, "ログインまたは新規登録をしてください", C_MUTED);
    }

    DrawLine(0, 58, SCREEN_W, 58, C_BORDER);
}

/* 左側サイドバーメニューを描画する */
void DrawSidebar(int currentScreen)
{
    const char* names[] = {
        "ホーム", "やることリスト", "蔵書管理",
        "成績・GPA", "単語帳", "ログアウト"
    };

    int screens[] = {
        HOME, TODO, BOOKS, GPA,
        DICTIONARY, LOGIN
    };

    int y = 92;

    DrawBox(0, 59, 235, SCREEN_H, GetColor(10, 23, 51), TRUE);
    DrawString(22, 76, "メインメニュー", C_MUTED);

    for (int i = 0; i < 6; i++) {
        unsigned int color = C_PANEL;

        if (screens[i] == currentScreen)
            color = C_BLUE;
        else if (i == 5)
            color = GetColor(110, 30, 45);

        DrawPanel(12, y, 210, 43, color);
        DrawString(27, y + 12, names[i], C_WHITE);

        y += 53;
    }

    DrawLine(235, 59, 235, SCREEN_H, C_BORDER);
}

/* ホーム画面（4つの機能カード）を描画する */
void DrawHome(void)
{
    const char* names[] = {
        "やることリスト", "蔵書管理",
        "成績・GPA計算", "単語帳"
    };

    const char* desc[] = {
        "追加時に本日（2026/12/14）を自動登録",
        "所有している本の情報を管理",
        "登録科目数を指定し、全科目のGPAを計算",
        "単語の追加・検索・更新・削除・お気に入り"
    };

    unsigned int colors[] = {
        C_ORANGE, C_GREEN, C_PURPLE, C_CYAN
    };

    char welcomeText[140];
    sprintf(welcomeText, "ようこそ、%sさん", authSession.loggedInUser);

    DrawString(270, 85, welcomeText, C_CYAN);
    DrawString(270, 119, "ホーム", C_WHITE);
    DrawString(270, 151, "利用したい機能を選択してください。", C_MUTED);

    for (int i = 0; i < 4; i++) {
        int x = 270 + (i % 2) * 440;
        int y = 200 + (i / 2) * 195;

        DrawPanel(x, y, 410, 165, C_CARD);
        DrawBox(x, y, x + 410, y + 5, colors[i], TRUE);
        DrawString(x + 24, y + 28, names[i], colors[i]);
        DrawString(x + 24, y + 65, desc[i], C_MUTED);
        DrawButton(x + 24, y + 108, 125, 36, "開く  >", colors[i]);
    }

    DrawString(270, 615, "ヒント: アカウントを切り替える場合は左メニューの「ログアウト」を押してください。", C_MUTED);
}

void DrawTableHeader(int x, int y, int w, const char* text)
{
    DrawBox(x, y, x + w, y + 34, GetColor(24, 55, 105), TRUE);
    DrawString(x + 12, y + 8, text, C_WHITE);
}

/* 大文字・小文字を区別せずに部分一致検索する */
int ContainsIgnoreCase(const char* text, const char* query)
{
    if (text == NULL || query == NULL) {
        return 0;
    }

    // 検索文字列が空なら全件表示
    if (query[0] == '\0') {
        return 1;
    }

    int textLen = (int)strlen(text);
    int queryLen = (int)strlen(query);

    if (queryLen > textLen) {
        return 0;
    }

    for (int i = 0; i <= textLen - queryLen; i++) {
        if (_strnicmp(text + i, query, queryLen) == 0) {
            return 1;
        }
    }

    return 0;
}

/* 各機能画面（やることリスト・蔵書管理・成績GPA・単語帳）を描画する */
void DrawModule(int screen)
{
    if (!IsUserAuthenticated()) return;

    const char* title = "";
    const char* subtitle = "";

    switch (screen) {
    case TODO:
        title = "やることリスト";
        subtitle = "追加時に2026/12/14が自動設定され、更新時は元の登録日を保持します。";
        break;
    case BOOKS:
        title = "蔵書管理";
        subtitle = "個人の書籍データを登録・検索・更新・削除します。";
        break;
    case GPA:
        title = "成績・GPA管理";
        subtitle = "科目をまとめて登録し、登録日・今回のGPAを履歴として保存します。";
        break;
    case DICTIONARY:
        title = "単語帳";
        subtitle = "dictionary.txt で単語の登録・検索・編集・削除・お気に入りを管理します。";
        break;
    default:
        return;
    }

    DrawString(270, 90, title, C_WHITE);
    DrawString(270, 125, subtitle, C_MUTED);

    if (screen == TODO || screen == BOOKS) {
        DrawButton(270, 175, 105, 38, "追加", C_GREEN);
        DrawButton(385, 175, 105, 38, "削除", C_RED);
        DrawButton(500, 175, 105, 38, "更新", C_BLUE);
        DrawButton(615, 175, 105, 38, "検索", C_PURPLE);
        DrawButton(730, 175, 120, 38, "全件表示", C_CARD);

        DrawPanel(270, 235, 900, 335, C_PANEL);
        char lineBuf[256];
        int row = 0;

        // table display for to do list
        if (screen == TODO) {
            DrawTableHeader(285, 250, 870, "ID      件名                    メモ                        登録日");
            for (int i = 0; i < todoCount && row < 6; i++) {
                if (ContainsIgnoreCase(todoList[i].title, todoSearchQuery)) {
                    sprintf(lineBuf, "%-7d %-22s %-24s %s",
                        todoList[i].id, todoList[i].title, todoList[i].note, todoList[i].date);
                    DrawString(300, 300 + row * 38, lineBuf, C_WHITE);
                    row++;
                }
            }
            if (row == 0) DrawString(300, 300, "該当するタスクがありません。", C_MUTED);
        }
        // table display for books
        else {
            DrawTableHeader(285, 250, 870, "ID        書名                       著者                 価格（円）");
            for (int i = 0; i < bookCount && row < 6; i++) {
                if (ContainsIgnoreCase(bookList[i].title, bookSearchQuery)) {
                    sprintf(lineBuf, "%-9d %-26s %-20s %d円",
                        bookList[i].id, bookList[i].title, bookList[i].author, bookList[i].price);
                    DrawString(300, 300 + row * 38, lineBuf, C_WHITE);
                    row++;
                }
            }
            if (row == 0) DrawString(300, 300, "該当する書籍がありません。", C_MUTED);
        }

        DrawString(285, 538, statusMsg, C_CYAN);
    }
    else if (screen == GPA) {
        DrawPanel(270, 175, 550, 350, C_PANEL);
        DrawPanel(845, 175, 325, 350, C_PANEL);

        const SubjectInfo* displaySubjects = subList;
        int displayCount = subCount;
        char buf[180];
        if (selectedGpaBatchIndex >= 0 && selectedGpaBatchIndex < gpaBatchCount) {
            GpaBatch* selected = &gpaBatches[selectedGpaBatchIndex];
            displaySubjects = selected->subjects;
            displayCount = selected->subjectCount;
            sprintf(buf, "履歴 #%d  %s（この回の登録内容）", selectedGpaBatchIndex + 1, selected->date);
        }
        else {
            sprintf(buf, "全登録科目一覧（最新8件を表示）");
        }
        DrawString(295, 195, buf, C_CYAN);
        DrawString(295, 220, "科目名                         点数       Grade", C_MUTED);

        int firstIndex = (displayCount > 8) ? displayCount - 8 : 0;
        int row = 0;
        for (int i = firstIndex; i < displayCount; i++) {
            sprintf(buf, "%d. %-27.27s %3d点       %c",
                i + 1, displaySubjects[i].name, displaySubjects[i].mark, displaySubjects[i].grade);
            DrawString(295, 255 + row * 32, buf, C_WHITE);
            row++;
        }
        if (displayCount == 0) {
            DrawString(295, 255, "登録されている科目はありません。", C_MUTED);
        }

        DrawString(865, 195, "GPA結果", C_PURPLE);
        if (selectedGpaBatchIndex >= 0 && selectedGpaBatchIndex < gpaBatchCount) {
            GpaBatch* selected = &gpaBatches[selectedGpaBatchIndex];
            sprintf(buf, "今回の登録科目数: %d", selected->subjectCount);
            DrawString(865, 255, buf, C_WHITE);
            sprintf(buf, "今回のTotal GPA: %.2f", selected->totalGpa);
            DrawString(865, 310, buf, C_YELLOW);
            sprintf(buf, "全体の科目数: %d", subCount);
            DrawString(865, 385, buf, C_WHITE);
            sprintf(buf, "Overall GPA: %.2f", CalculateOverallGpa());
            DrawString(865, 425, buf, C_CYAN);
        }
        else {
            sprintf(buf, "登録科目数: %d", subCount);
            DrawString(865, 255, buf, C_WHITE);
            sprintf(buf, "Overall GPA: %.2f / 4.00", CalculateOverallGpa());
            DrawString(865, 310, buf, C_YELLOW);
            sprintf(buf, "保存済み履歴: %d 回", gpaBatchCount);
            DrawString(865, 385, buf, C_CYAN);
            DrawString(865, 425, "最近の履歴", C_MUTED);
            int historyStart = (gpaBatchCount > 3) ? gpaBatchCount - 3 : 0;
            int historyRow = 0;
            for (int h = historyStart; h < gpaBatchCount; h++) {
                sprintf(buf, "#%d  %s  GPA %.2f", h + 1,
                    gpaBatches[h].date, gpaBatches[h].totalGpa);
                DrawString(865, 450 + historyRow * 24, buf, C_WHITE);
                historyRow++;
            }
        }

        DrawButton(270, 550, 150, 38, "科目を追加", C_GREEN);
        DrawButton(430, 550, 135, 38, "履歴を見る", C_PURPLE);
        DrawButton(575, 550, 125, 38, "全体表示", C_CARD);
        DrawButton(710, 550, 100, 38, "全削除", C_RED);
        DrawString(830, 559, statusMsg, C_CYAN);
    }
    else if (screen == DICTIONARY) {
        DrawButton(270, 175, 115, 38, "単語追加", C_GREEN);
        DrawButton(395, 175, 105, 38, "検索", C_PURPLE);
        DrawButton(510, 175, 105, 38, "更新", C_BLUE);
        DrawButton(625, 175, 105, 38, "削除", C_RED);
        DrawButton(740, 175, 125, 38, "お気に入り", C_ORANGE);
        DrawButton(875, 175, 115, 38, "全件表示", C_CARD);

        DrawPanel(270, 228, 350, 342, C_PANEL);
        DrawPanel(640, 228, 530, 342, C_PANEL);
        DrawString(290, 245, "単語一覧", C_CYAN);

        int shown = 0;
        for (int i = 0; i < dictCount && shown < 8; i++) {
            if (DictContainsIgnoreCase(dictData[i].word, dictSearchQuery)) {
                char itemBuf[90];
                if (dictData[i].isFavorite) {
                    sprintf(itemBuf, "%s  [お気に入り]", dictData[i].word);
                }
                else {
                    sprintf(itemBuf, "%s", dictData[i].word);
                }
                unsigned int col = (i == selectedDictIndex) ? C_CYAN : (dictData[i].isFavorite ? C_YELLOW : C_WHITE);
                DrawString(290, 280 + shown * 32, itemBuf, col);
                shown++;
            }
        }
        if (shown == 0) {
            DrawString(290, 280, "該当する単語が見つかりません。", C_MUTED);
        }

        DrawString(660, 245, "単語の意味・詳細", C_PURPLE);
        if (dictCount > 0 && selectedDictIndex >= 0 && selectedDictIndex < dictCount) {
            char wBuf[140];
            sprintf(wBuf, "単語: %s%s",
                dictData[selectedDictIndex].word,
                dictData[selectedDictIndex].isFavorite ? "  [お気に入り]" : "");
            DrawString(660, 288, wBuf, dictData[selectedDictIndex].isFavorite ? C_YELLOW : C_WHITE);
            DrawString(660, 332, dictData[selectedDictIndex].definition, C_WHITE);
        }
        else {
            DrawString(660, 288, "単語が選択されていません。", C_MUTED);
        }

        DrawString(270, 582, statusMsg, C_CYAN);
    }
}

/* ログイン・新規アカウント登録画面を描画する */
void DrawAuthScreen(int screen, int activeField)
{
    const char* title = (screen == LOGIN) ? "ログイン" : "新規アカウント登録";

    DrawPanel(370, 115, 540, 490, C_PANEL);
    DrawString(555, 150, "学生管理システム", C_CYAN);
    DrawString(555, 192, title, C_WHITE);

    DrawString(420, 255, "ユーザー名:", C_MUTED);
    DrawBox(565, 245, 565 + 290, 245 + 40, C_CARD, TRUE);
    DrawBox(565, 245, 565 + 290, 245 + 40, (activeField == 1) ? C_CYAN : C_BORDER, FALSE);
    DrawString(577, 256, inputUser[0] ? inputUser : "クリックしてユーザー名を入力",
        inputUser[0] ? C_WHITE : C_MUTED);
    if (activeField == 1) {
        DrawInputCursor(577, 256, inputUser);
    }

    char maskedPass[50] = "";
    int pLen = (int)strlen(inputPass);
    for (int k = 0; k < pLen && k < 48; k++) maskedPass[k] = '*';
    maskedPass[pLen] = '\0';

    DrawString(420, 315, "パスワード:", C_MUTED);
    DrawBox(565, 305, 565 + 290, 305 + 40, C_CARD, TRUE);
    DrawBox(565, 305, 565 + 290, 305 + 40, (activeField == 2) ? C_CYAN : C_BORDER, FALSE);
    DrawString(577, 316, inputPass[0] ? maskedPass : "クリックしてパスワードを入力",
        inputPass[0] ? C_WHITE : C_MUTED);
    if (activeField == 2) {
        DrawInputCursor(577, 316, maskedPass);
    }

    if (screen == REGISTER) {
        char maskedConfirm[50] = "";
        int cLen = (int)strlen(inputConfirmPass);
        for (int k = 0; k < cLen && k < 48; k++) maskedConfirm[k] = '*';
        maskedConfirm[cLen] = '\0';

        DrawString(420, 375, "パスワード確認:", C_MUTED);
        DrawBox(565, 365, 565 + 290, 365 + 40, C_CARD, TRUE);
        DrawBox(565, 365, 565 + 290, 365 + 40, (activeField == 3) ? C_CYAN : C_BORDER, FALSE);
        DrawString(577, 376, inputConfirmPass[0] ? maskedConfirm : "もう一度パスワードを入力",
            inputConfirmPass[0] ? C_WHITE : C_MUTED);
        if (activeField == 3) {
            DrawInputCursor(577, 376, maskedConfirm);
        }

        DrawButton(565, 430, 135, 42, "登録する", C_GREEN);
        DrawButton(715, 430, 140, 42, "< ログインへ", C_CARD);
    }
    else {
        DrawButton(565, 375, 135, 42, "ログイン", C_BLUE);
        DrawButton(715, 375, 140, 42, "新規登録 >", C_GREEN);
    }

    DrawString(420, 505, authSession.authMsg, authSession.authMsgColor);
    DrawString(420, 545, "Enter: 確定  |  枠外クリックまたはESC: キャンセル", C_MUTED);
}

/* 認証画面の指定フィールドで inline 入力を開始する */
void InlineInputAuth(int screen, int fieldId, int boxX, int boxY, int boxW, int boxH,
    char* buffer, int maxLen, bool masked)
{
    bool cancelled = false;
    gActiveAuthScreen = screen;
    gActiveAuthField = fieldId;
    ReadLineDx(buffer, maxLen, masked, RedrawAuthCallback, fieldId,
        boxX, boxY, boxW, boxH, &cancelled);
    gActiveAuthField = 0;
    if (cancelled) {
        strcpy(authSession.authMsg, "入力をキャンセルしました。");
        authSession.authMsgColor = C_MUTED;
    }
}

/* -------------------------------------------------------------------------
 * 関数名: WinMain
 * 処理内容: アプリケーションのエントリーポイント。DXライブラリ初期化、
 *           各データファイルの読み込み、メインループ（入力・描画）を行う。
 * ------------------------------------------------------------------------- */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    (void)hInstance;
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    int currentScreen = LOGIN;
    int mx, my;
    int mouseNow, mousePrev = 0, mousePressed;

    ChangeWindowMode(TRUE);
    SetGraphMode(SCREEN_W, SCREEN_H, 32);
    SetMainWindowText("学生管理システム");

    if (DxLib_Init() == -1) {
        return -1;
    }

    InitPalette();
    authSession.authMsgColor = C_ORANGE;

    SetDrawScreen(DX_SCREEN_BACK);
    SetFontSize(18);
    SetUseIMEFlag(TRUE);

    // 起動時に各ファイルからデータを読み込む
    LoadBooks();
    LoadTodos();
    LoadGpaFromFile();
    LoadDictionaryFile();

    MenuItem menu[] = {
        { 12,  92, 210, 43, "ホーム",         C_BLUE, HOME },
        { 12, 145, 210, 43, "やることリスト", C_CARD, TODO },
        { 12, 198, 210, 43, "蔵書管理",       C_CARD, BOOKS },
        { 12, 251, 210, 43, "成績・GPA",      C_CARD, GPA },
        { 12, 304, 210, 43, "単語帳",         C_CARD, DICTIONARY },
        { 12, 357, 210, 43, "ログアウト",     C_CARD, LOGIN }
    };

    while (ProcessMessage() == 0) {
        GetMousePoint(&mx, &my);
        mouseNow = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;
        mousePressed = mouseNow && !mousePrev;
        mousePrev = mouseNow;

        if (CheckHitKey(KEY_INPUT_ESCAPE)) {
            break;
        }

        /* ==================== 1. 認証フロー ==================== */
        if (!IsUserAuthenticated() || currentScreen == LOGIN || currentScreen == REGISTER) {
            if (currentScreen != LOGIN && currentScreen != REGISTER) {
                currentScreen = LOGIN;
            }

            if (mousePressed) {
                bool isLoginBtn = (currentScreen == LOGIN) && IsInside(mx, my, 565, 375, 135, 42);
                bool isRegSwitchBtn = (currentScreen == LOGIN) && IsInside(mx, my, 715, 375, 140, 42);
                bool isRegSubmitBtn = (currentScreen == REGISTER) && IsInside(mx, my, 565, 430, 135, 42);
                bool isBackLoginBtn = (currentScreen == REGISTER) && IsInside(mx, my, 715, 430, 140, 42);

                if (isLoginBtn) {
                    if (AuthenticateUser(inputUser, inputPass)) {
                        CompleteLoginSession(inputUser, C_ORANGE);
                        inputUser[0] = '\0';
                        inputPass[0] = '\0';
                        currentScreen = HOME;
                    }
                    else {
                        LogoutSession("ユーザー名またはパスワードが正しくありません。", C_RED);
                    }
                }
                else if (isRegSwitchBtn) {
                    inputUser[0] = '\0';
                    inputPass[0] = '\0';
                    inputConfirmPass[0] = '\0';
                    authSession.authMsg[0] = '\0';
                    currentScreen = REGISTER;
                }
                else if (isRegSubmitBtn) {
                    int res = RegisterUserAccount(inputUser, inputPass, inputConfirmPass);
                    if (res == 1) {
                        authSession.authMsgColor = C_GREEN;
                        strcpy(authSession.authMsg, "アカウントを作成しました。ログインしてください。");
                        inputPass[0] = '\0';
                        inputConfirmPass[0] = '\0';
                        currentScreen = LOGIN;
                    }
                    else if (res == -1) {
                        authSession.authMsgColor = C_RED;
                        strcpy(authSession.authMsg, "そのユーザー名はすでに使われています。");
                    }
                    else if (res == -2) {
                        authSession.authMsgColor = C_RED;
                        strcpy(authSession.authMsg, "確認用パスワードが一致しません。");
                    }
                    else if (res == -3) {
                        authSession.authMsgColor = C_RED;
                        strcpy(authSession.authMsg, "空白は使えず、パスワードは4文字以上必要です。");
                    }
                    else {
                        authSession.authMsgColor = C_RED;
                        strcpy(authSession.authMsg, "すべての項目を入力してください。");
                    }
                }
                else if (isBackLoginBtn) {
                    inputUser[0] = '\0';
                    inputPass[0] = '\0';
                    inputConfirmPass[0] = '\0';
                    authSession.authMsg[0] = '\0';
                    currentScreen = LOGIN;
                }
                else if (IsInside(mx, my, 565, 305, 290, 40)) {
                    InlineInputAuth(currentScreen, 2, 565, 305, 290, 40, inputPass, 49, true);
                }
                else if (currentScreen == REGISTER && IsInside(mx, my, 565, 365, 290, 40)) {
                    InlineInputAuth(currentScreen, 3, 565, 365, 290, 40, inputConfirmPass, 49, true);
                }
                else if (IsInside(mx, my, 565, 245, 290, 40)) {
                    InlineInputAuth(currentScreen, 1, 565, 245, 290, 40, inputUser, 49, false);
                }
                else if (IsInside(mx, my, 0, 58, SCREEN_W, SCREEN_H - 58)) {
                    InlineInputAuth(currentScreen, 1, 565, 245, 290, 40, inputUser, 49, false);
                }
            }
        }
        /* ==================== 2. メイン画面処理 ==================== */
        else {
            if (!GuardFeatureAccess(&currentScreen, LOGIN, C_RED)) {
                continue;
            }

            // サイドバーのメニュー操作
            for (int i = 0; i < 6; i++) {
                if (Clicked(mx, my, mousePressed, menu[i].x, menu[i].y, menu[i].w, menu[i].h)) {
                    if (menu[i].screen == LOGIN) {
                        LogoutSession("ログアウトしました。", C_CYAN);
                    }
                    currentScreen = menu[i].screen;
                    strcpy(statusMsg, "準備完了");
                }
            }

            // ホーム画面の4カード選択
            if (IsUserAuthenticated() && currentScreen == HOME && mousePressed) {
                for (int i = 0; i < 4; i++) {
                    int x = 270 + (i % 2) * 440;
                    int y = 200 + (i / 2) * 195;
                    if (IsInside(mx, my, x, y, 410, 165)) {
                        currentScreen = (i == 0) ? TODO :
                            (i == 1) ? BOOKS :
                            (i == 2) ? GPA : DICTIONARY;
                        strcpy(statusMsg, "準備完了");
                    }
                }
            }

            // 蔵書管理イベント
            if (IsUserAuthenticated() && currentScreen == BOOKS && mousePressed) {
                if (IsInside(mx, my, 270, 175, 105, 38)) {
                    char title[50] = "", author[50] = "";
                    int id = 0, price = 0;
                    if (!InputNumberDx("書籍IDを入力してください（1?9999）:", 1, 9999, &id)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputTextDx("書名を入力してください:", title, 49)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputTextDx("著者名を入力してください:", author, 49)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputNumberDx("価格（円）を入力してください:", 0, 1000000, &price)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (AddBookLogic(id, title, author, price)) {
                        strcpy(statusMsg, "書籍を追加しました。");
                    }
                    else {
                        strcpy(statusMsg, "エラー: IDが重複しているか、書名が空です。");
                    }
                }
                else if (IsInside(mx, my, 385, 175, 105, 38)) {
                    int id = 0;
                    if (!InputNumberDx("削除する書籍IDを入力してください:", 1, 9999, &id)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (DeleteBookLogic(id)) {
                        strcpy(statusMsg, "書籍を削除しました。");
                    }
                    else {
                        strcpy(statusMsg, "エラー: 指定された書籍IDが見つかりません。");
                    }
                }
                else if (IsInside(mx, my, 500, 175, 105, 38)) {
                    char title[50] = "", author[50] = "";
                    int id = 0, price = 0;
                    if (!InputNumberDx("更新する書籍IDを入力してください:", 1, 9999, &id)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputTextDx("新しい書名を入力してください:", title, 49)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputTextDx("新しい著者名を入力してください:", author, 49)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputNumberDx("新しい価格（円）を入力してください:", 0, 1000000, &price)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (UpdateBookLogic(id, title, author, price)) {
                        strcpy(statusMsg, "書籍情報を更新しました。");
                    }
                    else {
                        strcpy(statusMsg, "エラー: 指定された書籍IDが見つかりません。");
                    }
                }
                else if (IsInside(mx, my, 615, 175, 105, 38)) {
                    if (InputTextDx("検索する書名（空欄で全件）:", bookSearchQuery, 49)) {
                        sprintf(statusMsg, "「%s」の検索結果を表示中", bookSearchQuery);
                    }
                    else {
                        strcpy(statusMsg, "検索をキャンセルしました。");
                    }
                }
                else if (IsInside(mx, my, 730, 175, 120, 38)) {
                    bookSearchQuery[0] = '\0';
                    LoadBooks();
                    strcpy(statusMsg, "すべての書籍を表示中");
                }
            }

            // やることリストイベント（日付入力なし・追加時は2026/12/14自動登録・更新時は元日付維持）
            if (IsUserAuthenticated() && currentScreen == TODO && mousePressed) {
                if (IsInside(mx, my, 270, 175, 105, 38)) {
                    char title[50] = "", note[80] = "";
                    int id = 0;
                    if (!InputNumberDx("タスクIDを入力してください（1?9999）:", 1, 9999, &id)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputTextDx("件名を入力してください:", title, 49)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputTextDx("メモを入力してください:", note, 79)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (AddTodoLogic(id, title, note, DEFAULT_TODO_DATE)) {
                        strcpy(statusMsg, "タスクを追加しました（登録日: 2026/12/14）");
                    }
                    else {
                        strcpy(statusMsg, "エラー: IDが重複しているか、件名が空です。");
                    }
                }
                else if (IsInside(mx, my, 385, 175, 105, 38)) {
                    int id = 0;
                    if (!InputNumberDx("削除するタスクIDを入力してください:", 1, 9999, &id)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (DeleteTodoLogic(id)) {
                        strcpy(statusMsg, "タスクを削除しました。");
                    }
                    else {
                        strcpy(statusMsg, "エラー: 指定されたタスクIDが見つかりません。");
                    }
                }
                else if (IsInside(mx, my, 500, 175, 105, 38)) {
                    char title[50] = "", note[80] = "";
                    int id = 0;
                    if (!InputNumberDx("更新するタスクIDを入力してください:", 1, 9999, &id)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputTextDx("新しい件名を入力してください:", title, 49)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputTextDx("新しいメモを入力してください:", note, 79)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (UpdateTodoLogic(id, title, note, NULL)) {
                        strcpy(statusMsg, "タスクを更新しました（登録日はそのまま維持）");
                    }
                    else {
                        strcpy(statusMsg, "エラー: 指定されたタスクIDが見つかりません。");
                    }
                }
                else if (IsInside(mx, my, 615, 175, 105, 38)) {
                    if (InputTextDx("検索する件名（空欄で全件）:", todoSearchQuery, 49)) {
                        sprintf(statusMsg, "「%s」の検索結果を表示中", todoSearchQuery);
                    }
                    else {
                        strcpy(statusMsg, "検索をキャンセルしました。");
                    }
                }
                else if (IsInside(mx, my, 730, 175, 120, 38)) {
                    todoSearchQuery[0] = '\0';
                    LoadTodos();
                    strcpy(statusMsg, "すべてのタスクを表示中");
                }
            }

            // 成績・GPAイベント
            if (IsUserAuthenticated() && currentScreen == GPA && mousePressed) {
                if (IsInside(mx, my, 270, 550, 150, 38)) {
                    int subjectsToAdd = 0;
                    int addedCount = 0;
                    int mark = 0;
                    SubjectInfo* newSubjects = NULL;

                    if (!InputNumberDx("今回追加する科目数を入力してください（1～10）:", 1, 10, &subjectsToAdd)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else {
                        newSubjects = (SubjectInfo*)calloc((size_t)subjectsToAdd, sizeof(SubjectInfo));
                        if (!newSubjects) {
                            strcpy(statusMsg, "メモリを確保できませんでした。");
                        }
                        else {
                            for (int i = 0; i < subjectsToAdd; i++) {
                                char prompt[256];
                                sprintf(prompt, "%d / %d 科目目：科目名を入力してください:", i + 1, subjectsToAdd);
                                if (!InputTextDx(prompt, newSubjects[i].name, 49)) break;

                                sprintf(prompt, "%s の点数を入力してください（0～100）:", newSubjects[i].name);
                                if (!InputNumberDx(prompt, 0, 100, &mark)) break;

                                newSubjects[i].mark = mark;
                                newSubjects[i].grade = CalcGrade(mark);
                                addedCount++;
                            }

                            if (addedCount > 0) {
                                if (AddGpaBatchLogic(newSubjects, addedCount)) {
                                    selectedGpaBatchIndex = gpaBatchCount - 1;
                                    sprintf(statusMsg, "%d 科目を履歴 #%d として保存しました。今回のGPA: %.2f",
                                        addedCount, gpaBatchCount, gpaBatches[gpaBatchCount - 1].totalGpa);
                                }
                                else {
                                    strcpy(statusMsg, "GPA履歴の保存に失敗しました。");
                                }
                            }
                            else {
                                strcpy(statusMsg, "科目の登録をキャンセルしました。");
                            }
                            free(newSubjects);
                        }
                    }
                }
                else if (IsInside(mx, my, 430, 550, 135, 38)) {
                    if (gpaBatchCount <= 0) {
                        strcpy(statusMsg, "保存された履歴はありません。");
                    }
                    else {
                        int historyNo = 0;
                        if (InputNumberDx("表示する履歴番号を入力してください（1～保存回数）:", 1, gpaBatchCount, &historyNo)) {
                            selectedGpaBatchIndex = historyNo - 1;
                            sprintf(statusMsg, "履歴 #%d（%s）を表示中です。",
                                historyNo, gpaBatches[selectedGpaBatchIndex].date);
                        }
                        else {
                            strcpy(statusMsg, "履歴の選択をキャンセルしました。");
                        }
                    }
                }
                else if (IsInside(mx, my, 575, 550, 125, 38)) {
                    selectedGpaBatchIndex = -1;
                    strcpy(statusMsg, "全登録科目のGPAを表示中です。");
                }
                else if (IsInside(mx, my, 710, 550, 100, 38)) {
                    ClearGpaLogic();
                    strcpy(statusMsg, "すべてのGPA履歴を削除しました。");
                }
            }

            // 単語帳イベント
            if (IsUserAuthenticated() && currentScreen == DICTIONARY && mousePressed) {
                if (IsInside(mx, my, 270, 175, 115, 38)) {
                    char w[50] = "", def[100] = "";
                    if (!InputTextDx("追加する単語を入力してください:", w, 49)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputTextDx("意味・説明を入力してください:", def, 99)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (AddWordEntry(w, def)) {
                        selectedDictIndex = dictCount - 1;
                        strcpy(statusMsg, "単語を dictionary.txt に追加しました。");
                    }
                    else {
                        strcpy(statusMsg, "エラー: 空欄・数字のみ・重複単語は追加できません。");
                    }
                }
                else if (IsInside(mx, my, 395, 175, 105, 38)) {
                    if (InputTextDx("検索する単語（空欄で全件）:", dictSearchQuery, 49)) {
                        if (dictSearchQuery[0] != '\0') {
                            int idx = FindWordIndex(dictSearchQuery);
                            if (idx != -1) {
                                selectedDictIndex = idx;
                                sprintf(statusMsg, "「%s」が見つかりました。", dictData[idx].word);
                            }
                            else {
                                sprintf(statusMsg, "「%s」は見つかりませんでした。", dictSearchQuery);
                            }
                        }
                        else {
                            strcpy(statusMsg, "すべての単語を表示中");
                        }
                    }
                    else {
                        strcpy(statusMsg, "検索をキャンセルしました。");
                    }
                }
                else if (IsInside(mx, my, 510, 175, 105, 38)) {
                    char w[50] = "", newDef[100] = "";
                    if (!InputTextDx("意味を更新する単語を入力してください:", w, 49)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (!InputTextDx("新しい意味を入力してください:", newDef, 99)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (UpdateWordDefinition(w, newDef)) {
                        int idx = FindWordIndex(w);
                        if (idx != -1) selectedDictIndex = idx;
                        strcpy(statusMsg, "単語の意味を更新しました。");
                    }
                    else {
                        strcpy(statusMsg, "エラー: 単語が見つからないか、意味が空です。");
                    }
                }
                else if (IsInside(mx, my, 625, 175, 105, 38)) {
                    char w[50] = "";
                    if (!InputTextDx("削除する単語を入力してください:", w, 49)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else if (DeleteWordEntry(w)) {
                        if (selectedDictIndex >= dictCount) {
                            selectedDictIndex = (dictCount > 0) ? dictCount - 1 : 0;
                        }
                        strcpy(statusMsg, "単語を削除しました。");
                    }
                    else {
                        strcpy(statusMsg, "エラー: 指定された単語が見つかりません。");
                    }
                }
                else if (IsInside(mx, my, 740, 175, 125, 38)) {
                    char w[50] = "";
                    if (dictCount > 0 && selectedDictIndex >= 0 && selectedDictIndex < dictCount) {
                        strcpy(w, dictData[selectedDictIndex].word);
                    }
                    if (!InputTextDx("お気に入りを切り替える単語（選択中のままならEnter）:", w, 49)) {
                        strcpy(statusMsg, "キャンセルしました。");
                    }
                    else {
                        int idx = FindWordIndex(w);
                        if (idx != -1) {
                            bool nextFav = !dictData[idx].isFavorite;
                            if (ToggleFavoriteDictWord(dictData[idx].word, nextFav)) {
                                selectedDictIndex = idx;
                                sprintf(statusMsg, "「%s」を%s",
                                    dictData[idx].word,
                                    nextFav ? "お気に入りに追加しました。" : "お気に入りから外しました。");
                            }
                        }
                        else {
                            strcpy(statusMsg, "エラー: 指定された単語が見つかりません。");
                        }
                    }
                }
                else if (IsInside(mx, my, 875, 175, 115, 38)) {
                    dictSearchQuery[0] = '\0';
                    LoadDictionaryFile();
                    selectedDictIndex = 0;
                    strcpy(statusMsg, "すべての単語を表示中");
                }
                else {
                    int shown = 0;
                    for (int i = 0; i < dictCount && shown < 8; i++) {
                        if (DictContainsIgnoreCase(dictData[i].word, dictSearchQuery)) {
                            int itemY = 280 + shown * 32;
                            if (IsInside(mx, my, 285, itemY - 4, 320, 26)) {
                                selectedDictIndex = i;
                                sprintf(statusMsg, "「%s」を選択中%s",
                                    dictData[i].word,
                                    dictData[i].isFavorite ? "（お気に入り）" : "");
                            }
                            shown++;
                        }
                    }
                }
            }
        }

        /* ==================== 描画処理 ==================== */
        ClearDrawScreen();
        DrawBox(0, 0, SCREEN_W, SCREEN_H, C_BG, TRUE);
        DrawHeader();

        if (!IsUserAuthenticated() || currentScreen == LOGIN || currentScreen == REGISTER) {
            DrawAuthScreen(currentScreen, 0);
        }
        else {
            DrawSidebar(currentScreen);
            if (currentScreen == HOME) {
                DrawHome();
            }
            else {
                DrawModule(currentScreen);
            }
        }

        ScreenFlip();
    }

    DxLib_End();
    return 0;
}