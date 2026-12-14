// gpa.h (完全日本語版 - 成績・GPA計算)
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SUBJECTS 8
#define GPA_TERM_DATE "2026/12/14"

// 科目ごとの点数・単位・GP（グレードポイント）
typedef struct {
    char name[50];  // 科目名
    int mark;       // 点数（0?100点）
    int credit;     // 単位数（1?4）
    int gradePoint; // GP（4?0）
} SubjectInfo;

static SubjectInfo subList[MAX_SUBJECTS];
static int subCount = 0;

/* 末尾の改行文字を削除する */
static inline void GpaTrimNewline(char* s) {
    if (!s) return;
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

/* 点数（0?100）からGP（4.0基準）を計算する */
static inline int CalcGradePoint(int mark) {
    if (mark >= 80) return 4;
    if (mark >= 70) return 3;
    if (mark >= 60) return 2;
    if (mark >= 50) return 1;
    return 0;
}

/* 科目一覧と集計結果を gpa_result.txt に保存する */
static inline void SaveGpaToFile(void) {
    FILE* fp = fopen("gpa_result.txt", "w");
    if (!fp) return;

    int totalPoint = 0;
    int totalCredit = 0;

    fprintf(fp, "# 成績・GPA記録（%s）\n", GPA_TERM_DATE);
    for (int i = 0; i < subCount; i++) {
        fprintf(fp, "%s|%d|%d|%d\n",
            subList[i].name,
            subList[i].mark,
            subList[i].credit,
            subList[i].gradePoint);
        totalPoint += subList[i].gradePoint * subList[i].credit;
        totalCredit += subList[i].credit;
    }

    double gpa = (totalCredit > 0) ? (double)totalPoint / totalCredit : 0.0;
    fprintf(fp, "# 集計: 科目数=%d | 合計ポイント=%d | 合計単位=%d | GPA=%.2f\n",
        subCount, totalPoint, totalCredit, gpa);
    fclose(fp);
}

/* gpa_result.txt から科目データを読み込む（'#' で始まるコメント・集計行は除外） */
static inline void LoadGpaFromFile(void) {
    subCount = 0;
    FILE* fp = fopen("gpa_result.txt", "r");
    if (!fp) return;

    char line[200];
    while (subCount < MAX_SUBJECTS && fgets(line, sizeof(line), fp) != NULL) {
        GpaTrimNewline(line);
        if (line[0] == '\0' || line[0] == '#') continue;

        char name[50] = "";
        int mark = 0, credit = 0, gp = 0;
        if (sscanf(line, "%49[^|]|%d|%d|%d", name, &mark, &credit, &gp) == 4) {
            strncpy(subList[subCount].name, name, sizeof(subList[subCount].name) - 1);
            subList[subCount].name[sizeof(subList[subCount].name) - 1] = '\0';
            subList[subCount].mark = mark;
            subList[subCount].credit = credit;
            subList[subCount].gradePoint = gp;
            subCount++;
        }
    }
    fclose(fp);
}

/* 科目を追加してGPを計算し、ファイルへ保存する */
static inline bool AddSubjectLogic(const char* name, int mark, int credit) {
    if (subCount >= MAX_SUBJECTS) return false;

    const char* safeName = (name && name[0] != '\0') ? name : "科目";
    int safeMark = (mark < 0) ? 0 : ((mark > 100) ? 100 : mark);
    int safeCredit = (credit < 1) ? 1 : ((credit > 4) ? 4 : credit);

    strncpy(subList[subCount].name, safeName, sizeof(subList[subCount].name) - 1);
    subList[subCount].name[sizeof(subList[subCount].name) - 1] = '\0';
    subList[subCount].mark = safeMark;
    subList[subCount].credit = safeCredit;
    subList[subCount].gradePoint = CalcGradePoint(safeMark);
    subCount++;

    SaveGpaToFile();
    return true;
}

/* 登録済みの科目をすべて削除して保存する */
static inline void ClearGpaLogic(void) {
    subCount = 0;
    SaveGpaToFile();
}