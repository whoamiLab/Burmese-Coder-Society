#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECT 10
#define MAX 100


// Store information about one subject
typedef struct {
    char name[200];
    int mark;
    int gradePoint;
    char letterGrade;
} Subject;


// Store one complete GPA record
typedef struct {
    char date[20];
    int subjectCount;
    Subject sub[MAX_SUBJECT];
    int totalPoint;
    double GPA;
} Record;


// Get the letter grade based on marks
char getLetterGrade(int mark) {

    if (mark >= 90) {
        return 'A';
    } else if (mark >= 80) {
        return 'B';
    } else if (mark >= 70) {
        return 'C';
    } else if (mark >= 60) {
        return 'D';
    } else {
        return 'F';
    }
}


// Get the GPA evaluation
const char *getGPAEvaluation(double GPA) {

    if (GPA >= 3.50) {
        return "秀";
    } else if (GPA >= 3.00) {
        return "優";
    } else if (GPA >= 2.00) {
        return "良";
    } else if (GPA >= 1.00) {
        return "可";
    } else {
        return "不可";
    }
}


// Calculate grade points and GPA
void calculate(Record records[], int n) {

    records[n].totalPoint = 0;

    for (int i = 0; i < records[n].subjectCount; i++) {

        int mark = records[n].sub[i].mark;

        if (mark >= 90) {
            records[n].sub[i].gradePoint = 4;
        } else if (mark >= 80) {
            records[n].sub[i].gradePoint = 3;
        } else if (mark >= 70) {
            records[n].sub[i].gradePoint = 2;
        } else if (mark >= 60) {
            records[n].sub[i].gradePoint = 1;
        } else {
            records[n].sub[i].gradePoint = 0;
        }

        records[n].sub[i].letterGrade = getLetterGrade(mark);

        records[n].totalPoint += records[n].sub[i].gradePoint;
    }

    if (records[n].subjectCount > 0) {
        records[n].GPA =
            (double)records[n].totalPoint / records[n].subjectCount;
    } else {
        records[n].GPA = 0.0;
    }
}


// Enter one new GPA record
void inputRecord(Record records[], int n) {

    int y, m, d;

    printf("登録日を入力してください（YYYY-MM-DD）：");
    scanf("%19s", records[n].date);

    while (
        strlen(records[n].date) != 10 ||
        sscanf(records[n].date, "%d-%d-%d", &y, &m, &d) != 3 ||
        records[n].date[4] != '-' ||
        records[n].date[7] != '-' ||
        m < 1 || m > 12 ||
        d < 1 || d > 31
    ) {
        printf("日付の形式が正しくありません。YYYY-MM-DD形式で入力してください：");
        scanf("%19s", records[n].date);
    }

    printf("科目数を入力してください（1～%d）：", MAX_SUBJECT);
    scanf("%d", &records[n].subjectCount);

    while (
        records[n].subjectCount < 1 ||
        records[n].subjectCount > MAX_SUBJECT
    ) {
        printf("科目数は1～%dの範囲で入力してください：", MAX_SUBJECT);
        scanf("%d", &records[n].subjectCount);
    }

    for (int i = 0; i < records[n].subjectCount; i++) {

        printf("\n--- 科目%d ---\n", i + 1);

        printf("科目名を入力してください：");
        scanf(" %199[^\n]", records[n].sub[i].name);

        // Convert the subject name to uppercase
        int j = 0;

        while (records[n].sub[i].name[j] != '\0') {
            records[n].sub[i].name[j] =
                (char)toupper(
                    (unsigned char)records[n].sub[i].name[j]
                );
            j++;
        }

        printf("点数を入力してください：");
        scanf("%d", &records[n].sub[i].mark);

        while (
            records[n].sub[i].mark > 100 ||
            records[n].sub[i].mark < 0
        ) {
            printf("点数は0～100の範囲で入力してください：");
            scanf("%d", &records[n].sub[i].mark);
        }
    }

    calculate(records, n);
}


// Write one record into an opened file
void writeRecord(FILE *fp, Record records[], int n) {

    fprintf(fp, "%s\n", records[n].date);
    fprintf(fp, "%d\n", records[n].subjectCount);

    for (int i = 0; i < records[n].subjectCount; i++) {
        fprintf(fp, "%s\n", records[n].sub[i].name);
        fprintf(fp, "%d\n", records[n].sub[i].mark);
    }
}


// Save one new record at the end of the file
void saveRecord(Record records[], int n) {

    FILE *fp = fopen("gpa_data.txt", "a");

    if (fp == NULL) {
        printf("エラー：ファイルを開けません。\n");
        return;
    }

    writeRecord(fp, records, n);

    fclose(fp);

    printf("記録を追加しました。\n");
    printf("gpa_data.txt に保存しました。\n");
}


// Save all records again
void saveAllRecords(Record records[], int count) {

    FILE *fp = fopen("gpa_data.txt", "w");

    if (fp == NULL) {
        printf("エラー：ファイルを開けません。\n");
        return;
    }

    for (int k = 0; k < count; k++) {
        writeRecord(fp, records, k);
    }

    fclose(fp);
}


// Load saved records when the program starts
int loadRecords(Record records[]) {

    int count = 0;

    FILE *fp = fopen("gpa_data.txt", "r");

    if (fp == NULL) {
        return 0;
    }

    while (
        count < MAX &&
        fscanf(fp, "%19s", records[count].date) == 1
    ) {

        if (
            fscanf(fp, "%d", &records[count].subjectCount) != 1 ||
            records[count].subjectCount < 1 ||
            records[count].subjectCount > MAX_SUBJECT
        ) {
            printf("警告：ファイル形式が正しくないため、読み込みを中止します。\n");
            break;
        }

        int valid = 1;

        for (int i = 0; i < records[count].subjectCount; i++) {

            if (
                fscanf(
                    fp, " %199[^\n]",
                    records[count].sub[i].name
                ) != 1 ||
                fscanf(
                    fp, "%d",
                    &records[count].sub[i].mark
                ) != 1
            ) {
                valid = 0;
                break;
            }
        }

        if (!valid) {
            printf("警告：ファイル内の記録が不完全です。\n");
            break;
        }

        calculate(records, count);

        count++;
    }

    fclose(fp);

    return count;
}


// Display all GPA records
void showRecords(Record records[], int count) {

    if (count == 0) {
        printf("記録がありません。\n");
        return;
    }

    for (int k = 0; k < count; k++) {

        printf("\n=====================================================================\n");
        printf("記録番号：%d   日付：%s\n", k + 1, records[k].date);
        printf("---------------------------------------------------------------------\n");

        printf(
            "   %-25s %10s %10s %10s\n",
            "科目名", "点数", "評価点", "成績"
        );

        for (int i = 0; i < records[k].subjectCount; i++) {

            printf("%d. %-24s", i + 1, records[k].sub[i].name);
            printf("%10d", records[k].sub[i].mark);
            printf("%10d", records[k].sub[i].gradePoint);
            printf("%10c\n", records[k].sub[i].letterGrade);
        }

        printf("---------------------------------------------------------------------\n");
        printf("合計評価ポイント：%d\n", records[k].totalPoint);
        printf("GPA：%.2f\n", records[k].GPA);
        printf("GPA評価：%s\n", getGPAEvaluation(records[k].GPA));
    }
}


// Search for a record using its date
void searchByDate(Record records[], int count) {

    char searchDate[20];
    int found = 0;

    if (count == 0) {
        printf("検索できる記録がありません。\n");
        return;
    }

    printf("検索する日付を入力してください（YYYY-MM-DD）：");
    scanf("%19s", searchDate);

    for (int k = 0; k < count; k++) {

        if (strcmp(records[k].date, searchDate) == 0) {

            printf("\n記録が見つかりました。\n");

            printf("\n=====================================================================\n");
            printf("記録番号：%d   日付：%s\n", k + 1, records[k].date);
            printf("---------------------------------------------------------------------\n");

            printf(
                "   %-25s %10s %10s %10s\n",
                "科目名", "点数", "評価点", "成績"
            );

            for (int i = 0; i < records[k].subjectCount; i++) {

                printf("%d. %-24s", i + 1, records[k].sub[i].name);
                printf("%10d", records[k].sub[i].mark);
                printf("%10d", records[k].sub[i].gradePoint);
                printf("%16c\n", records[k].sub[i].letterGrade);
            }

            printf("---------------------------------------------------------------------\n");
            printf("合計評価ポイント：%d\n", records[k].totalPoint);
            printf("GPA：%.2f\n", records[k].GPA);
            printf("GPA評価：%s\n", getGPAEvaluation(records[k].GPA));

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("%s の記録は見つかりませんでした。\n", searchDate);
    }
}


// Delete one record
int deleteRecord(Record records[], int count) {

    int num;
    char sure;

    if (count == 0) {
        printf("削除できる記録がありません。\n");
        return count;
    }

    printf("\n--- 記録一覧 ---\n");

    for (int k = 0; k < count; k++) {
        printf(
            "%d. %s   GPA：%.2f\n",
            k + 1, records[k].date, records[k].GPA
        );
    }

    printf("削除する記録番号を入力してください（0：キャンセル）：");
    scanf("%d", &num);

    while (num < 0 || num > count) {
        printf("記録番号は0～%dの範囲で入力してください：", count);
        scanf("%d", &num);
    }

    if (num == 0) {
        printf("キャンセルしました。\n");
        return count;
    }

    printf(
        "記録%d（%s）を削除しますか？（y：はい / n：いいえ）：",
        num, records[num - 1].date
    );
    scanf(" %c", &sure);

    if (sure != 'y' && sure != 'Y') {
        printf("キャンセルしました。\n");
        return count;
    }

    for (int k = num - 1; k < count - 1; k++) {
        records[k] = records[k + 1];
    }

    count--;

    saveAllRecords(records, count);

    printf("記録を削除しました。\n");

    return count;
}


// Sort records by GPA
void sortByGPA(Record records[], int count, int order) {

    for (int i = 0; i < count - 1; i++) {

        for (int j = 0; j < count - 1 - i; j++) {

            int shouldSwap = 0;

            if (
                order == 1 &&
                records[j].GPA > records[j + 1].GPA
            ) {
                shouldSwap = 1;
            }

            else if (
                order == 2 &&
                records[j].GPA < records[j + 1].GPA
            ) {
                shouldSwap = 1;
            }

            if (shouldSwap) {

                Record temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
}


// Sort records by date
void sortByDate(Record records[], int count, int order) {

    for (int i = 0; i < count - 1; i++) {

        for (int j = 0; j < count - 1 - i; j++) {

            int result = strcmp(
                records[j].date,
                records[j + 1].date
            );

            int shouldSwap = 0;

            if (order == 1 && result > 0) {
                shouldSwap = 1;
            }

            else if (order == 2 && result < 0) {
                shouldSwap = 1;
            }

            if (shouldSwap) {

                Record temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
}


// Main function
int main(void) {

    static Record records[MAX];

    int count = loadRecords(records);

    int choice = -1;

    while (choice != 0) {

        printf("\n===== GPA管理メニュー =====\n");
        printf("1. 記録を追加\n");
        printf("2. すべての記録を表示\n");
        printf("3. GPA順に並べ替え\n");
        printf("4. 日付順に並べ替え\n");
        printf("5. 記録を削除\n");
        printf("6. 日付で記録を検索\n");
        printf("0. 終了\n");
        printf("選択: ");

        if (scanf("%d", &choice) != 1) {
            printf("入力が正しくありません。\n");
            return 1;
        }

        // Add a new record
        if (choice == 1) {

            if (count >= MAX) {
                printf("記録件数が上限に達しています。\n");
            } else {
                inputRecord(records, count);
                saveRecord(records, count);
                count++;
            }
        }

        // Display every record
        else if (choice == 2) {
            showRecords(records, count);
        }

        // Sort by GPA
        else if (choice == 3) {

            int order;

            printf("\n--- GPA順に並べ替え ---\n");
            printf("1. 昇順（低い順）\n");
            printf("2. 降順（高い順）\n");
            printf("選択してください：");

            if (scanf("%d", &order) != 1) {
                printf("入力が正しくありません。\n");
                return 1;
            }

            if (order == 1 || order == 2) {

                sortByGPA(records, count, order);

                saveAllRecords(records, count);

                showRecords(records, count);

            } else {
                printf("1または2を選択してください。\n");
            }
        }

        // Sort by date
        else if (choice == 4) {

            int order;

            printf("\n--- 日付順に並べ替え ---\n");
            printf("1. 昇順（古い日付から新しい日付）\n");
            printf("2. 降順（新しい日付から古い日付）\n");
            printf("選択してください：");

            if (scanf("%d", &order) != 1) {
                printf("入力が正しくありません。\n");
                return 1;
            }

            if (order == 1 || order == 2) {

                sortByDate(records, count, order);

                saveAllRecords(records, count);

                showRecords(records, count);

            } else {
                printf("1または2を選択してください。\n");
            }
        }

        // Delete a record
        else if (choice == 5) {
            count = deleteRecord(records, count);
        }

        // Search for one record by date
        else if (choice == 6) {
            searchByDate(records, count);
        }

        // Exit the program
        else if (choice == 0) {
            printf("プログラムを終了します。\n");
        }

        // Handle an invalid menu number
        else {
            printf("0～6の番号を選択してください。\n");
        }
    }

    return 0;
}