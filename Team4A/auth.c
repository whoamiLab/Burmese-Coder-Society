#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAX_USERS 100

struct UserAccount {
    char username[50];
    char password[50];
};

// Function Declarations
int HasSpace(const char* str);
int RegisterUserAccount(const char* username, const char* password, const char* confirmPass);
int AuthenticateUser(const char* username, const char* password);

// Space ပါမပါ စစ်ဆေးပေးမည့် Function (1 = ပါသည်, 0 = မပါပါ)
int HasSpace(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ') {
            return 1;
        }
    }
    return 0;
}

// အကောင့်အသစ် Register လုပ်မည့် Function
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
    if (fp == NULL) {
        return 0;
    }

    fprintf(fp, "%s|%s\n", username, password);
    fclose(fp);
    return 1;
}

// Login စစ်ဆေးမည့် Function (1 = မှန်သည်, 0 = မှားသည်)
int AuthenticateUser(const char* username, const char* password) {
    if (username[0] == '\0' || password[0] == '\0') {
        return 0;
    }

    FILE* fp = fopen("users.txt", "r");
    if (fp == NULL) {
        return 0;
    }

    char fUser[50], fPass[50];
    while (fscanf(fp, "%49[^|]|%49[^\n]\n", fUser, fPass) == 2) {
        if (strcmp(fUser, username) == 0 && strcmp(fPass, password) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Console မှာ သီးသန့် စမ်းသပ်Run ကြည့်ဖို့ main()
int main(void) {
    int choice;
    char username[50];
    char password[50];
    char confirmPass[50];

    while (1) {
        printf("\n==== Student Authentication System ====\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter Username: ");
            scanf(" %49[^\n]", username);

            printf("Enter Password (min 4 chars, no spaces): ");
            scanf(" %49[^\n]", password);

            printf("Confirm Password: ");
            scanf(" %49[^\n]", confirmPass);

            int res = RegisterUserAccount(username, password, confirmPass);
            if (res == 1) {
                printf("Account created successfully! Please Login.\n");
            } else if (res == -1) {
                printf("Error: Username already exists!\n");
            } else if (res == -2) {
                printf("Error: Passwords do not match!\n");
            } else if (res == -3) {
                printf("Error: No spaces allowed & Password must be at least 4 characters!\n");
            } else {
                printf("Error: Please fill in all fields!\n");
            }
        }
        else if (choice == 2) {
            printf("Enter Username: ");
            scanf(" %49[^\n]", username);

            printf("Enter Password: ");
            scanf(" %49[^\n]", password);

            if (AuthenticateUser(username, password) == 1) {
                printf("Login successful! Welcome, %s!\n", username);
            } else {
                printf("Invalid Username or Password!\n");
            }
        }
        else if (choice == 3) {
            printf("Goodbye!\n");
            break;
        }
        else {
            printf("Invalid choice! Please enter 1 to 3.\n");
        }
    }

    return 0;
}