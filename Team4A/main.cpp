#define _CRT_SECURE_NO_WARNINGS
#include "DxLib.h"
#include "auth.h"
#include "books.h"
#include "todo.h"
#include "gpa.h"


/* Student Management System - Complete Integrated Version */

#define SCREEN_W 1280
#define SCREEN_H 720

#define COLOR_BG       GetColor(8, 17, 42)
#define COLOR_PANEL    GetColor(15, 31, 66)
#define COLOR_CARD     GetColor(20, 40, 82)
#define COLOR_BORDER   GetColor(40, 75, 135)
#define COLOR_WHITE    GetColor(240, 245, 255)
#define COLOR_MUTED    GetColor(155, 177, 210)
#define COLOR_BLUE     GetColor(20, 110, 245)
#define COLOR_GREEN    GetColor(0, 190, 135)
#define COLOR_ORANGE   GetColor(245, 155, 40)
#define COLOR_PURPLE   GetColor(155, 80, 240)
#define COLOR_RED      GetColor(235, 65, 85)
#define COLOR_CYAN     GetColor(0, 200, 210)

enum Screen {
    HOME,
    TODO,
    BOOKS,
    GPA,
    DICTIONARY,
    LOGIN,
    REGISTER
};

typedef struct {
    int x, y, w, h;
    const char* text;
    unsigned int color;
    int screen;
} MenuItem;

// Global Variables
char bookSearchQuery[50] = "";
char todoSearchQuery[50] = "";
char statusMsg[100] = "Ready.";

// Auth Session & Input Variables
bool isLoggedIn = false;
char loggedInUser[50] = "";
char inputUser[50] = "";
char inputPass[50] = "";
char inputConfirmPass[50] = "";
char authMsg[100] = "";
unsigned int authMsgColor = 0;

/* ==================== INPUT HELPER FUNCTIONS ==================== */
void ClearDxKeyBuffer() {
    while (ProcessMessage() == 0 && CheckHitKeyAll() != 0) {
        WaitTimer(10);
    }
    ClearInputCharBuf();
}

void InputTextDx(const char* prompt, char* buffer, int maxLen) {
    ClearDxKeyBuffer();
    int x = 390, y = 290;
    DrawBox(x, y, x + 500, y + 120, GetColor(10, 20, 45), TRUE);
    DrawBox(x, y, x + 500, y + 120, COLOR_CYAN, FALSE);
    DrawString(x + 20, y + 20, prompt, COLOR_WHITE);
    DrawBox(x + 20, y + 55, x + 480, y + 90, COLOR_CARD, TRUE);
    ScreenFlip();

    KeyInputString(x + 30, y + 63, maxLen, buffer, FALSE);
    ClearDxKeyBuffer();
}

int InputNumberDx(const char* prompt, int minVal, int maxVal) {
    ClearDxKeyBuffer();
    int x = 390, y = 290;
    DrawBox(x, y, x + 500, y + 120, GetColor(10, 20, 45), TRUE);
    DrawBox(x, y, x + 500, y + 120, COLOR_CYAN, FALSE);
    DrawString(x + 20, y + 20, prompt, COLOR_WHITE);
    DrawBox(x + 20, y + 55, x + 480, y + 90, COLOR_CARD, TRUE);
    ScreenFlip();

    int val = KeyInputNumber(x + 30, y + 63, maxVal, minVal, FALSE);
    ClearDxKeyBuffer();
    return val;
}

/* ==================== UI HELPER FUNCTIONS ==================== */
int IsInside(int mx, int my, int x, int y, int w, int h)
{
    return mx >= x && mx <= x + w &&
        my >= y && my <= y + h;
}

void DrawPanel(int x, int y, int w, int h, unsigned int color)
{
    DrawBox(x, y, x + w, y + h, color, TRUE);
    DrawBox(x, y, x + w, y + h, COLOR_BORDER, FALSE);
}

void DrawButton(int x, int y, int w, int h,
    const char* text, unsigned int color)
{
    DrawPanel(x, y, w, h, color);
    DrawString(x + 14, y + (h - 16) / 2,
        text, COLOR_WHITE);
}

int Clicked(int mx, int my, int mousePressed,
    int x, int y, int w, int h)
{
    return mousePressed &&
        IsInside(mx, my, x, y, w, h);
}

void DrawHeader(void)
{
    DrawBox(0, 0, SCREEN_W, 58, GetColor(13, 36, 79), TRUE);

    DrawString(24, 20, "STUDENT MANAGEMENT SYSTEM", COLOR_WHITE);

    if (isLoggedIn && loggedInUser[0] != '\0') {
        char userBanner[100];
        sprintf(userBanner, "Logged in as: %s  |  C PROJECT", loggedInUser);
        DrawString(860, 20, userBanner, COLOR_CYAN);
    }
    else {
        DrawString(850, 20, "Please Login or Register to Continue", COLOR_MUTED);
    }

    DrawLine(0, 58, SCREEN_W, 58, COLOR_BORDER);
}

void DrawSidebar(int currentScreen)
{
    const char* names[] = {
        "Home", "Todo List", "Books",
        "GPA", "Dictionary", "Logout"
    };

    int screens[] = {
        HOME, TODO, BOOKS, GPA,
        DICTIONARY, LOGIN
    };

    int i;
    int y = 92;

    DrawBox(0, 59, 235, SCREEN_H, GetColor(10, 23, 51), TRUE);
    DrawString(22, 76, "MAIN MENU", COLOR_MUTED);

    for (i = 0; i < 6; i++) {
        unsigned int color = COLOR_PANEL;

        if (screens[i] == currentScreen)
            color = COLOR_BLUE;
        else if (i == 5)
            color = GetColor(110, 30, 45);

        DrawPanel(12, y, 210, 43, color);
        DrawString(27, y + 13, names[i], COLOR_WHITE);

        y += 53;
    }

    DrawLine(235, 59, 235, SCREEN_H, COLOR_BORDER);
}

void DrawHome(void)
{
    const char* names[] = {
        "TODO LIST", "BOOKS MANAGEMENT",
        "GPA CALCULATOR", "DICTIONARY"
    };

    const char* desc[] = {
        "Manage your daily tasks", "Manage your personal books",
        "Calculate & track grades", "Learn new words (In Progress)"
    };

    unsigned int colors[] = {
        COLOR_ORANGE, COLOR_GREEN, COLOR_PURPLE, COLOR_CYAN
    };

    int i;
    int x, y;
    char welcomeText[100];
    sprintf(welcomeText, "Welcome back, %s!", loggedInUser);

    DrawString(270, 85, welcomeText, COLOR_CYAN);
    DrawString(270, 119, "Dashboard", COLOR_WHITE);
    DrawString(270, 151, "Choose a module to get started.", COLOR_MUTED);

    for (i = 0; i < 4; i++) {
        x = 270 + (i % 2) * 440;
        y = 200 + (i / 2) * 195;

        DrawPanel(x, y, 410, 165, COLOR_CARD);
        DrawBox(x, y, x + 410, y + 5, colors[i], TRUE);
        DrawString(x + 24, y + 28, names[i], colors[i]);
        DrawString(x + 24, y + 65, desc[i], COLOR_MUTED);
        DrawButton(x + 24, y + 108, 125, 36, "Open  >", colors[i]);
    }

    DrawString(270, 615, "Tip: Click Logout on the sidebar to switch accounts.", COLOR_MUTED);
}

void DrawTableHeader(int x, int y, int w, const char* text)
{
    DrawBox(x, y, x + w, y + 34, GetColor(24, 55, 105), TRUE);
    DrawString(x + 12, y + 10, text, COLOR_WHITE);
}

void DrawModule(int screen)
{
    const char* title = "";
    const char* subtitle = "";

    switch (screen) {
    case TODO:
        title = "Todo List";
        subtitle = "Add, update, delete, and search your daily tasks.";
        break;
    case BOOKS:
        title = "Books Management";
        subtitle = "Manage your personal library records.";
        break;
    case GPA:
        title = "GPA Management";
        subtitle = "Add subjects, marks & credits to calculate GPA.";
        break;
    case DICTIONARY:
        title = "Dictionary (Coming Soon)";
        subtitle = "Manage words, meanings and favorites.";
        break;
    default:
        return;
    }

    DrawString(270, 90, title, COLOR_WHITE);
    DrawString(270, 125, subtitle, COLOR_MUTED);

    if (screen == TODO || screen == BOOKS) {
        DrawButton(270, 175, 105, 38, "Add", COLOR_GREEN);
        DrawButton(385, 175, 105, 38, "Delete", COLOR_RED);
        DrawButton(500, 175, 105, 38, "Update", COLOR_BLUE);
        DrawButton(615, 175, 105, 38, "Search", COLOR_PURPLE);
        DrawButton(730, 175, 120, 38, "Show All", COLOR_CARD);

        DrawPanel(270, 235, 900, 335, COLOR_PANEL);
        char lineBuf[256];
        int row = 0;

        if (screen == TODO) {
            DrawTableHeader(285, 250, 870, "ID       TITLE                      NOTE");
            for (int i = 0; i < todoCount && row < 6; i++) {
                if (ContainsIgnoreCase(todoList[i].title, todoSearchQuery)) {
                    sprintf(lineBuf, "%-8d %-26s %s", todoList[i].id, todoList[i].title, todoList[i].note);
                    DrawString(300, 300 + row * 38, lineBuf, COLOR_WHITE);
                    row++;
                }
            }
            if (row == 0) DrawString(300, 300, "No tasks found.", COLOR_MUTED);
        }
        else {
            DrawTableHeader(285, 250, 870, "ID       TITLE                      AUTHOR               PRICE");
            for (int i = 0; i < bookCount && row < 6; i++) {
                if (ContainsIgnoreCase(bookList[i].title, bookSearchQuery)) {
                    sprintf(lineBuf, "%-8d %-26s %-20s %d Ks",
                        bookList[i].id, bookList[i].title, bookList[i].author, bookList[i].price);
                    DrawString(300, 300 + row * 38, lineBuf, COLOR_WHITE);
                    row++;
                }
            }
            if (row == 0) DrawString(300, 300, "No books found.", COLOR_MUTED);
        }

        DrawString(285, 538, statusMsg, COLOR_CYAN);
    }
    else if (screen == GPA) {
        DrawPanel(270, 175, 550, 350, COLOR_PANEL);
        DrawPanel(845, 175, 325, 350, COLOR_PANEL);

        DrawString(295, 195, "SUBJECTS & MARKS", COLOR_CYAN);

        int totalPoint = 0, totalCredit = 0;
        char buf[128];

        for (int i = 0; i < subCount; i++) {
            sprintf(buf, "%d. %-20s (Cr: %d)", i + 1, subList[i].name, subList[i].credit);
            DrawString(295, 240 + i * 33, buf, COLOR_WHITE);

            sprintf(buf, "%3d  [GP: %d]", subList[i].mark, subList[i].gradePoint);
            DrawString(645, 240 + i * 33, buf, COLOR_GREEN);

            totalPoint += subList[i].gradePoint * subList[i].credit;
            totalCredit += subList[i].credit;
        }
        if (subCount == 0) {
            DrawString(295, 245, "No subjects added yet.", COLOR_MUTED);
        }

        double gpa = (totalCredit > 0) ? (double)totalPoint / totalCredit : 0.0;

        DrawString(865, 195, "SUMMARY", COLOR_PURPLE);
        sprintf(buf, "Subjects: %d", subCount);
        DrawString(865, 245, buf, COLOR_WHITE);
        sprintf(buf, "Total Points: %d", totalPoint);
        DrawString(865, 285, buf, COLOR_WHITE);
        sprintf(buf, "Total Credits: %d", totalCredit);
        DrawString(865, 325, buf, COLOR_WHITE);
        sprintf(buf, "Final GPA: %.2f", gpa);
        DrawString(865, 375, buf, COLOR_ORANGE);

        DrawButton(270, 550, 165, 38, "Add Subject", COLOR_GREEN);
        DrawButton(450, 550, 140, 38, "Clear All", COLOR_RED);
        DrawString(615, 560, statusMsg, COLOR_CYAN);
    }
    else if (screen == DICTIONARY) {
        DrawPanel(270, 175, 350, 400, COLOR_PANEL);
        DrawPanel(640, 175, 530, 400, COLOR_PANEL);
        DrawString(290, 195, "WORD LIST", COLOR_CYAN);
        DrawString(290, 240, "computer", COLOR_WHITE);
        DrawString(290, 280, "algorithm", COLOR_WHITE);
        DrawString(660, 195, "WORD DETAILS", COLOR_PURPLE);
        DrawString(660, 245, "Word: computer", COLOR_WHITE);
        DrawString(660, 315, "A device used to process information.", COLOR_WHITE);
    }
}

void DrawAuthScreen(int screen, int activeField = 0)
{
    const char* title = (screen == LOGIN) ? "STUDENT LOGIN" : "REGISTER NEW ACCOUNT";

    DrawPanel(370, 115, 540, 490, COLOR_PANEL);
    DrawString(515, 150, "STUDENT MANAGEMENT SYSTEM", COLOR_CYAN);
    DrawString(545, 192, title, COLOR_WHITE);

    // 1. Username Box
    DrawString(420, 255, "Username:", COLOR_MUTED);
    DrawBox(565, 245, 565 + 290, 245 + 40, COLOR_CARD, TRUE);
    DrawBox(565, 245, 565 + 290, 245 + 40, (activeField == 1) ? COLOR_CYAN : COLOR_BORDER, FALSE);
    if (activeField != 1) {
        DrawString(577, 257, inputUser[0] ? inputUser : "Click to type username",
            inputUser[0] ? COLOR_WHITE : COLOR_MUTED);
    }

    // 2. Password Box
    char maskedPass[50] = "";
    int pLen = (int)strlen(inputPass);
    for (int k = 0; k < pLen && k < 48; k++) maskedPass[k] = '*';
    maskedPass[pLen] = '\0';

    DrawString(420, 315, "Password:", COLOR_MUTED);
    DrawBox(565, 305, 565 + 290, 305 + 40, COLOR_CARD, TRUE);
    DrawBox(565, 305, 565 + 290, 305 + 40, (activeField == 2) ? COLOR_CYAN : COLOR_BORDER, FALSE);
    if (activeField != 2) {
        DrawString(577, 317, inputPass[0] ? maskedPass : "Click to type password",
            inputPass[0] ? COLOR_WHITE : COLOR_MUTED);
    }

    // 3. Confirm Password Box (Register only)
    if (screen == REGISTER) {
        char maskedConfirm[50] = "";
        int cLen = (int)strlen(inputConfirmPass);
        for (int k = 0; k < cLen && k < 48; k++) maskedConfirm[k] = '*';
        maskedConfirm[cLen] = '\0';

        DrawString(420, 375, "Confirm Pass:", COLOR_MUTED);
        DrawBox(565, 365, 565 + 290, 365 + 40, COLOR_CARD, TRUE);
        DrawBox(565, 365, 565 + 290, 365 + 40, (activeField == 3) ? COLOR_CYAN : COLOR_BORDER, FALSE);
        if (activeField != 3) {
            DrawString(577, 377, inputConfirmPass[0] ? maskedConfirm : "Re-type password",
                inputConfirmPass[0] ? COLOR_WHITE : COLOR_MUTED);
        }

        DrawButton(565, 430, 135, 42, "Register", COLOR_GREEN);
        DrawButton(715, 430, 140, 42, "< Back Login", COLOR_CARD);
    }
    else {
        DrawButton(565, 375, 135, 42, "Login", COLOR_BLUE);
        DrawButton(715, 375, 140, 42, "Register >", COLOR_GREEN);
    }

    DrawString(420, 505, authMsg, authMsgColor);
    DrawString(420, 545, "Click inside a box to type, then press Enter.", COLOR_MUTED);
}

void InlineInputAuth(int screen, int fieldId, int boxX, int boxY, char* buffer, int maxLen) {
    ClearDxKeyBuffer();

    ClearDrawScreen();
    DrawBox(0, 0, SCREEN_W, SCREEN_H, COLOR_BG, TRUE);
    DrawHeader();
    DrawAuthScreen(screen, fieldId);
    ScreenFlip();

    KeyInputString(boxX + 12, boxY + 12, maxLen, buffer, FALSE);
    ClearDxKeyBuffer();
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    int currentScreen = LOGIN;
    int mx, my;
    int mouseNow, mousePrev = 0;
    int mousePressed;
    int i;

    authMsgColor = COLOR_ORANGE;

    MenuItem menu[] = {
        { 12, 92, 210, 43, "Home", COLOR_BLUE, HOME },
        { 12, 145, 210, 43, "Todo List", COLOR_CARD, TODO },
        { 12, 198, 210, 43, "Books", COLOR_CARD, BOOKS },
        { 12, 251, 210, 43, "GPA", COLOR_CARD, GPA },
        { 12, 304, 210, 43, "Dictionary", COLOR_CARD, DICTIONARY },
        { 12, 357, 210, 43, "Logout", COLOR_CARD, LOGIN }
    };

    ChangeWindowMode(TRUE);
    SetGraphMode(SCREEN_W, SCREEN_H, 32);
    SetMainWindowText("Student Management System - DXLib");

    if (DxLib_Init() == -1) {
        return -1;
    }

    SetDrawScreen(DX_SCREEN_BACK);
    SetFontSize(16);
    SetUseIMEFlag(FALSE); // ဂျပန် IME အလိုလိုပိတ်ထားမယ်

    LoadBooks();
    LoadTodos();
    LoadGpaFromFile();

    while (ProcessMessage() == 0) {
        GetMousePoint(&mx, &my);

        mouseNow = (GetMouseInput() & MOUSE_INPUT_LEFT) != 0;
        mousePressed = mouseNow && !mousePrev;
        mousePrev = mouseNow;

        if (CheckHitKey(KEY_INPUT_ESCAPE)) {
            break;
        }

        /* ==================== 1. AUTHENTICATION FLOW ==================== */
        if (!isLoggedIn || currentScreen == LOGIN || currentScreen == REGISTER) {
            if (mousePressed) {
                if (IsInside(mx, my, 565, 245, 290, 40)) {
                    InlineInputAuth(currentScreen, 1, 565, 245, inputUser, 49);
                }
                else if (IsInside(mx, my, 565, 305, 290, 40)) {
                    InlineInputAuth(currentScreen, 2, 565, 305, inputPass, 49);
                }

                if (currentScreen == LOGIN) {
                    if (IsInside(mx, my, 565, 375, 135, 42)) {
                        if (AuthenticateUser(inputUser, inputPass)) {
                            isLoggedIn = true;
                            strcpy(loggedInUser, inputUser);
                            inputUser[0] = '\0';
                            inputPass[0] = '\0';
                            authMsg[0] = '\0';
                            currentScreen = HOME;
                        }
                        else {
                            authMsgColor = COLOR_RED;
                            strcpy(authMsg, "Invalid Username or Password!");
                        }
                    }
                    else if (IsInside(mx, my, 715, 375, 140, 42)) {
                        inputUser[0] = '\0';
                        inputPass[0] = '\0';
                        inputConfirmPass[0] = '\0';
                        authMsg[0] = '\0';
                        currentScreen = REGISTER;
                    }
                }
                else if (currentScreen == REGISTER) {
                    if (IsInside(mx, my, 565, 365, 290, 40)) {
                        InlineInputAuth(currentScreen, 3, 565, 365, inputConfirmPass, 49);
                    }
                    else if (IsInside(mx, my, 565, 430, 135, 42)) {
                        int res = RegisterUserAccount(inputUser, inputPass, inputConfirmPass);
                        if (res == 1) {
                            authMsgColor = COLOR_GREEN;
                            strcpy(authMsg, "Account created! Please Login.");
                            inputPass[0] = '\0';
                            inputConfirmPass[0] = '\0';
                            currentScreen = LOGIN;
                        }
                        else if (res == -1) {
                            authMsgColor = COLOR_RED;
                            strcpy(authMsg, "Username already exists! Choose another.");
                        }
                        else if (res == -2) {
                            authMsgColor = COLOR_RED;
                            strcpy(authMsg, "Password and Confirm Password do not match!");
                        }
                        else if (res == -3) {
                            authMsgColor = COLOR_RED;
                            strcpy(authMsg, "No spaces allowed & Password min 4 chars!");
                        }
                        else {
                            authMsgColor = COLOR_RED;
                            strcpy(authMsg, "Please fill in all fields!");
                        }
                    }
                    else if (IsInside(mx, my, 715, 430, 140, 42)) {
                        inputUser[0] = '\0';
                        inputPass[0] = '\0';
                        inputConfirmPass[0] = '\0';
                        authMsg[0] = '\0';
                        currentScreen = LOGIN;
                    }
                }
            }
        }
        /* ==================== 2. MAIN SYSTEM ==================== */
        else {
            for (i = 0; i < 6; i++) {
                if (Clicked(mx, my, mousePressed, menu[i].x, menu[i].y, menu[i].w, menu[i].h)) {
                    if (menu[i].screen == LOGIN) {
                        isLoggedIn = false;
                        loggedInUser[0] = '\0';
                        authMsgColor = COLOR_CYAN;
                        strcpy(authMsg, "You have been logged out.");
                    }
                    currentScreen = menu[i].screen;
                    strcpy(statusMsg, "Ready.");
                }
            }

            if (currentScreen == HOME && mousePressed) {
                for (i = 0; i < 4; i++) {
                    int x = 270 + (i % 2) * 440;
                    int y = 200 + (i / 2) * 195;
                    if (IsInside(mx, my, x, y, 410, 165)) {
                        currentScreen = (i == 0) ? TODO :
                            (i == 1) ? BOOKS :
                            (i == 2) ? GPA : DICTIONARY;
                        strcpy(statusMsg, "Ready.");
                    }
                }
            }

            // Books Module Events
            if (currentScreen == BOOKS && mousePressed) {
                if (IsInside(mx, my, 270, 175, 105, 38)) {
                    char title[50] = "", author[50] = "";
                    int id = InputNumberDx("Enter Book ID (1 - 9999):", 1, 9999);
                    InputTextDx("Enter Book Title:", title, 49);
                    InputTextDx("Enter Author Name:", author, 49);
                    int price = InputNumberDx("Enter Book Price (Ks):", 0, 1000000);
                    if (AddBookLogic(id, title, author, price))
                        strcpy(statusMsg, "Book added successfully!");
                    else
                        strcpy(statusMsg, "Error: Duplicate ID or empty title!");
                }
                else if (IsInside(mx, my, 385, 175, 105, 38)) {
                    int id = InputNumberDx("Enter Book ID to Delete:", 1, 9999);
                    if (DeleteBookLogic(id))
                        strcpy(statusMsg, "Book deleted successfully!");
                    else
                        strcpy(statusMsg, "Error: Book ID not found!");
                }
                else if (IsInside(mx, my, 500, 175, 105, 38)) {
                    char title[50] = "", author[50] = "";
                    int id = InputNumberDx("Enter Book ID to Update:", 1, 9999);
                    InputTextDx("Enter New Book Title:", title, 49);
                    InputTextDx("Enter New Author Name:", author, 49);
                    int price = InputNumberDx("Enter New Book Price (Ks):", 0, 1000000);
                    if (UpdateBookLogic(id, title, author, price))
                        strcpy(statusMsg, "Book updated successfully!");
                    else
                        strcpy(statusMsg, "Error: Book ID not found!");
                }
                else if (IsInside(mx, my, 615, 175, 105, 38)) {
                    InputTextDx("Search Book Title (Empty for all):", bookSearchQuery, 49);
                    sprintf(statusMsg, "Showing search results for: '%s'", bookSearchQuery);
                }
                else if (IsInside(mx, my, 730, 175, 120, 38)) {
                    bookSearchQuery[0] = '\0';
                    LoadBooks();
                    strcpy(statusMsg, "Showing all books.");
                }
            }

            // Todo Module Events
            if (currentScreen == TODO && mousePressed) {
                if (IsInside(mx, my, 270, 175, 105, 38)) {
                    char title[50] = "", note[80] = "";
                    int id = InputNumberDx("Enter Todo ID (1 - 9999):", 1, 9999);
                    InputTextDx("Enter Task Title:", title, 49);
                    InputTextDx("Enter Note:", note, 79);
                    if (AddTodoLogic(id, title, note))
                        strcpy(statusMsg, "Task added successfully!");
                    else
                        strcpy(statusMsg, "Error: Duplicate ID or empty title!");
                }
                else if (IsInside(mx, my, 385, 175, 105, 38)) {
                    int id = InputNumberDx("Enter Todo ID to Delete:", 1, 9999);
                    if (DeleteTodoLogic(id))
                        strcpy(statusMsg, "Task deleted successfully!");
                    else
                        strcpy(statusMsg, "Error: Todo ID not found!");
                }
                else if (IsInside(mx, my, 500, 175, 105, 38)) {
                    char title[50] = "", note[80] = "";
                    int id = InputNumberDx("Enter Todo ID to Update:", 1, 9999);
                    InputTextDx("Enter New Task Title:", title, 49);
                    InputTextDx("Enter New Note:", note, 79);
                    if (UpdateTodoLogic(id, title, note))
                        strcpy(statusMsg, "Task updated successfully!");
                    else
                        strcpy(statusMsg, "Error: Todo ID not found!");
                }
                else if (IsInside(mx, my, 615, 175, 105, 38)) {
                    InputTextDx("Search Task Title (Empty for all):", todoSearchQuery, 49);
                    sprintf(statusMsg, "Showing search results for: '%s'", todoSearchQuery);
                }
                else if (IsInside(mx, my, 730, 175, 120, 38)) {
                    todoSearchQuery[0] = '\0';
                    LoadTodos();
                    strcpy(statusMsg, "Showing all tasks.");
                }
            }

            // GPA Module Events
            if (currentScreen == GPA && mousePressed) {
                if (IsInside(mx, my, 270, 550, 165, 38)) {
                    if (subCount >= MAX_SUBJECTS) {
                        strcpy(statusMsg, "Maximum 8 subjects reached!");
                    }
                    else {
                        char subName[50] = "";
                        InputTextDx("Enter Subject Name:", subName, 49);
                        int mark = InputNumberDx("Enter Marks (0 - 100):", 0, 100);
                        int credit = InputNumberDx("Enter Credit (1 - 4):", 1, 4);
                        AddSubjectLogic(subName, mark, credit);
                        strcpy(statusMsg, "Subject added & saved to gpa_result.txt!");
                    }
                }
                else if (IsInside(mx, my, 450, 550, 140, 38)) {
                    ClearGpaLogic();
                    strcpy(statusMsg, "All GPA subjects cleared.");
                }
            }
        }

        /* ==================== RENDERING ==================== */
        ClearDrawScreen();
        DrawBox(0, 0, SCREEN_W, SCREEN_H, COLOR_BG, TRUE);
        DrawHeader();

        if (!isLoggedIn || currentScreen == LOGIN || currentScreen == REGISTER) {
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