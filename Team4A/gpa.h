#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECTS 8

struct SubjectInfo {
    char name[50];
    int mark;
    int credit;
    int gradePoint;
};

SubjectInfo subList[MAX_SUBJECTS];
int subCount = 0;

int CalcGradePoint(int mark) {
    if (mark >= 90) return 4;
    if (mark >= 80) return 3;
    if (mark >= 70) return 2;
    if (mark >= 60) return 1;
    return 0;
}

void SaveGpaToFile() {
    FILE* fp = fopen("gpa_result.txt", "w");
    if (!fp) return;
    int totalPoint = 0, totalCredit = 0;
    for (int i = 0; i < subCount; i++) {
        fprintf(fp, "%s|%d|%d|%d\n", subList[i].name, subList[i].mark, subList[i].credit, subList[i].gradePoint);
        totalPoint += subList[i].gradePoint * subList[i].credit;
        totalCredit += subList[i].credit;
    }
    double gpa = (totalCredit > 0) ? (double)totalPoint / totalCredit : 0.0;
    fprintf(fp, "GPA: %.2f\n", gpa);
    fclose(fp);
}

void LoadGpaFromFile() {
    subCount = 0;
    FILE* fp = fopen("gpa_result.txt", "r");
    if (!fp) return;
    while (fscanf(fp, "%49[^|]|%d|%d|%d\n",
        subList[subCount].name,
        &subList[subCount].mark,
        &subList[subCount].credit,
        &subList[subCount].gradePoint) == 4) {
        subCount++;
        if (subCount >= MAX_SUBJECTS) break;
    }
    fclose(fp);
}

void AddSubjectLogic(const char* name, int mark, int credit) {
    if (subCount >= MAX_SUBJECTS || name[0] == '\0') return;
    int i;
    for (i = 0; name[i] && i < 49; i++) {
        subList[subCount].name[i] = (char)toupper((unsigned char)name[i]);
    }
    subList[subCount].name[i] = '\0';
    subList[subCount].mark = mark;
    subList[subCount].credit = credit;
    subList[subCount].gradePoint = CalcGradePoint(mark);
    subCount++;
    SaveGpaToFile();
}

void ClearGpaLogic() {
    subCount = 0;
    SaveGpaToFile();
}