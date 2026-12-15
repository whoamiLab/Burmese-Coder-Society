// gpa.h (DX Library GPA logic - batch history version)
#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define GPA_HISTORY_FILE "gpa_history.txt"
#define GPA_LEGACY_FILE "gpa_result.txt"

typedef struct {
    char name[50];
    int mark;
    char grade; // A / B / C / D / F
} SubjectInfo;

typedef struct {
    char date[20];
    SubjectInfo* subjects;
    int subjectCount;
    double totalGpa;
} GpaBatch;

// 全科目の集計（既存UIとの互換性を維持）
static SubjectInfo* subList = NULL;
static int subCount = 0;
static int subCapacity = 0;

// 登録1回ごとの履歴
static GpaBatch* gpaBatches = NULL;
static int gpaBatchCount = 0;
static int gpaBatchCapacity = 0;
static int selectedGpaBatchIndex = -1; // -1 = 全体表示

static inline void GpaTrimNewline(char* s) {
    if (!s) return;
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) s[--len] = '\0';
}

static inline char CalcGrade(int mark) {
    if (mark >= 80) return 'A';
    if (mark >= 70) return 'B';
    if (mark >= 60) return 'C';
    if (mark >= 50) return 'D';
    return 'F';
}

static inline double GradeToPoint(char grade) {
    switch (grade) {
    case 'A': return 4.0;
    case 'B': return 3.0;
    case 'C': return 2.0;
    case 'D': return 1.0;
    default: return 0.0;
    }
}

static inline double CalculateSubjectGpa(const SubjectInfo* subjects, int count) {
    if (!subjects || count <= 0) return 0.0;
    double total = 0.0;
    for (int i = 0; i < count; i++) total += GradeToPoint(subjects[i].grade);
    return total / (double)count;
}

static inline double CalculateOverallGpa(void) {
    return CalculateSubjectGpa(subList, subCount);
}

static inline void GetGpaToday(char* buffer, size_t bufferSize) {
    time_t now = time(NULL);
    struct tm localTime;
    if (bufferSize == 0) return;
    buffer[0] = '\0';
#ifdef _MSC_VER
    if (localtime_s(&localTime, &now) == 0) {
#else
    struct tm* timeInfo = localtime(&now);
    if (timeInfo != NULL) {
        localTime = *timeInfo;
#endif
        strftime(buffer, bufferSize, "%Y/%m/%d", &localTime);
    }
    else {
        strncpy(buffer, "日付不明", bufferSize - 1);
        buffer[bufferSize - 1] = '\0';
    }
    }

static inline bool EnsureGpaCapacity(int needed) {
    if (needed <= subCapacity) return true;
    int cap = subCapacity ? subCapacity : 16;
    while (cap < needed) {
        if (cap > 1073741823) return false;
        cap *= 2;
    }
    SubjectInfo* p = (SubjectInfo*)realloc(subList, (size_t)cap * sizeof(SubjectInfo));
    if (!p) return false;
    subList = p;
    subCapacity = cap;
    return true;
}

static inline bool EnsureGpaBatchCapacity(int needed) {
    if (needed <= gpaBatchCapacity) return true;
    int cap = gpaBatchCapacity ? gpaBatchCapacity : 8;
    while (cap < needed) {
        if (cap > 1073741823) return false;
        cap *= 2;
    }
    GpaBatch* p = (GpaBatch*)realloc(gpaBatches, (size_t)cap * sizeof(GpaBatch));
    if (!p) return false;
    gpaBatches = p;
    gpaBatchCapacity = cap;
    return true;
}

static inline bool AppendGpaBatchWithDate(const SubjectInfo * subjects, int count, const char* date) {
    if (!subjects || count <= 0) return false;
    if (!EnsureGpaCapacity(subCount + count) || !EnsureGpaBatchCapacity(gpaBatchCount + 1)) return false;

    SubjectInfo* copy = (SubjectInfo*)malloc((size_t)count * sizeof(SubjectInfo));
    if (!copy) return false;
    for (int i = 0; i < count; i++) {
        strncpy(copy[i].name, subjects[i].name, sizeof(copy[i].name) - 1);
        copy[i].name[sizeof(copy[i].name) - 1] = '\0';
        copy[i].mark = subjects[i].mark;
        copy[i].grade = subjects[i].grade;
    }

    GpaBatch* batch = &gpaBatches[gpaBatchCount];
    strncpy(batch->date, (date && date[0]) ? date : "日付不明", sizeof(batch->date) - 1);
    batch->date[sizeof(batch->date) - 1] = '\0';
    batch->subjects = copy;
    batch->subjectCount = count;
    batch->totalGpa = CalculateSubjectGpa(copy, count);

    for (int i = 0; i < count; i++) subList[subCount + i] = copy[i];
    subCount += count;
    gpaBatchCount++;
    return true;
}

static inline void SaveGpaHistoryToFile(void) {
    FILE* fp = fopen(GPA_HISTORY_FILE, "w");
    if (!fp) return;
    fprintf(fp, "# GPA_HISTORY_V2\n");
    for (int b = 0; b < gpaBatchCount; b++) {
        const GpaBatch* batch = &gpaBatches[b];
        fprintf(fp, "B|%s|%d|%.4f\n", batch->date, batch->subjectCount, batch->totalGpa);
        for (int i = 0; i < batch->subjectCount; i++) {
            const SubjectInfo* s = &batch->subjects[i];
            fprintf(fp, "S|%s|%d|%c\n", s->name, s->mark, s->grade);
        }
    }
    fclose(fp);
}

static inline void FreeGpaHistoryMemory(void) {
    for (int i = 0; i < gpaBatchCount; i++) free(gpaBatches[i].subjects);
    free(gpaBatches);
    gpaBatches = NULL;
    gpaBatchCount = 0;
    gpaBatchCapacity = 0;
    subCount = 0;
    selectedGpaBatchIndex = -1;
}

static inline void LoadGpaFromFile(void) {
    FreeGpaHistoryMemory();
    FILE* fp = fopen(GPA_HISTORY_FILE, "r");
    if (fp) {
        char line[256];
        SubjectInfo* pending = NULL;
        int pendingCount = 0, pendingCapacity = 0;
        char pendingDate[20] = "日付不明";
        int expectedCount = 0;
        double pendingSavedGpa = 0.0;
        bool hasPendingSavedGpa = false;
        while (fgets(line, sizeof(line), fp)) {
            GpaTrimNewline(line);
            if (line[0] == '\0' || line[0] == '#') continue;
            if (line[0] == 'B' && line[1] == '|') {
                if (pendingCount > 0) {
                    if (AppendGpaBatchWithDate(pending, pendingCount, pendingDate) && hasPendingSavedGpa) {
                        gpaBatches[gpaBatchCount - 1].totalGpa = pendingSavedGpa;
                    }
                }
                pendingCount = 0;
                expectedCount = 0;
                pendingSavedGpa = 0.0;
                hasPendingSavedGpa = false;
                int headerFields = sscanf(line, "B|%19[^|]|%d|%lf", pendingDate, &expectedCount, &pendingSavedGpa);
                if (headerFields < 2) {
                    strncpy(pendingDate, "日付不明", sizeof(pendingDate) - 1);
                    expectedCount = 0;
                }
                if (headerFields >= 3) hasPendingSavedGpa = true;
            }
            else if (line[0] == 'S' && line[1] == '|') {
                char name[50] = "";
                int mark = 0;
                char grade = 'F';
                if (sscanf(line, "S|%49[^|]|%d|%c", name, &mark, &grade) == 3) {
                    if (pendingCount >= pendingCapacity) {
                        int cap = pendingCapacity ? pendingCapacity * 2 : 8;
                        SubjectInfo* p = (SubjectInfo*)realloc(pending, (size_t)cap * sizeof(SubjectInfo));
                        if (!p) break;
                        pending = p;
                        pendingCapacity = cap;
                    }
                    strncpy(pending[pendingCount].name, name, sizeof(pending[pendingCount].name) - 1);
                    pending[pendingCount].name[sizeof(pending[pendingCount].name) - 1] = '\0';
                    pending[pendingCount].mark = mark;
                    pending[pendingCount].grade = (grade == 'A' || grade == 'B' || grade == 'C' || grade == 'D' || grade == 'F') ? grade : CalcGrade(mark);
                    pendingCount++;
                }
            }
        }
        if (pendingCount > 0) {
            if (AppendGpaBatchWithDate(pending, pendingCount, pendingDate) && hasPendingSavedGpa) {
                gpaBatches[gpaBatchCount - 1].totalGpa = pendingSavedGpa;
            }
        }
        free(pending);
        fclose(fp);
        return;
    }

    // 旧 gpa_result.txt を初回のみ読み込み、日付付き履歴へ移行する
    fp = fopen(GPA_LEGACY_FILE, "r");
    if (!fp) return;
    char line[256];
    char legacyDate[20] = "日付不明";
    SubjectInfo* legacy = NULL;
    int count = 0, capacity = 0;
    while (fgets(line, sizeof(line), fp)) {
        GpaTrimNewline(line);
        if (line[0] == '#') {
            char extracted[20] = "";
            if (sscanf(line, "# 成績記録（%19[^）]）", extracted) == 1) {
                strncpy(legacyDate, extracted, sizeof(legacyDate) - 1);
                legacyDate[sizeof(legacyDate) - 1] = '\0';
            }
            continue;
        }
        if (line[0] == '\0') continue;
        char name[50] = "";
        int mark = 0, oldA = 0, oldB = 0;
        char grade = '\0';
        int fields = sscanf(line, "%49[^|]|%d|%c", name, &mark, &grade);
        if (!(fields == 3 && (grade == 'A' || grade == 'B' || grade == 'C' || grade == 'D' || grade == 'F'))) {
            fields = sscanf(line, "%49[^|]|%d|%d|%d", name, &mark, &oldA, &oldB);
            if (fields < 3) fields = sscanf(line, "%49[^|]|%d|%d", name, &mark, &oldB);
            if (fields < 3) continue;
            grade = CalcGrade(mark);
        }
        if (count >= capacity) {
            int cap = capacity ? capacity * 2 : 8;
            SubjectInfo* p = (SubjectInfo*)realloc(legacy, (size_t)cap * sizeof(SubjectInfo));
            if (!p) break;
            legacy = p;
            capacity = cap;
        }
        strncpy(legacy[count].name, name, sizeof(legacy[count].name) - 1);
        legacy[count].name[sizeof(legacy[count].name) - 1] = '\0';
        legacy[count].mark = mark;
        legacy[count].grade = grade;
        count++;
    }
    fclose(fp);
    if (count > 0) {
        AppendGpaBatchWithDate(legacy, count, legacyDate);
        SaveGpaHistoryToFile();
    }
    free(legacy);
}

// 入力した科目一式を「1回分の履歴」として保存する
static inline bool AddGpaBatchLogic(const SubjectInfo * subjects, int count) {
    char today[20];
    GetGpaToday(today, sizeof(today));
    if (!AppendGpaBatchWithDate(subjects, count, today)) return false;
    SaveGpaHistoryToFile();
    return true;
}

// 旧コードとの互換用：1科目を1回分の履歴として追加
static inline bool AddSubjectLogic(const char* name, int mark) {
    SubjectInfo subject;
    const char* safeName = (name && name[0]) ? name : "科目";
    strncpy(subject.name, safeName, sizeof(subject.name) - 1);
    subject.name[sizeof(subject.name) - 1] = '\0';
    subject.mark = (mark < 0) ? 0 : ((mark > 100) ? 100 : mark);
    subject.grade = CalcGrade(subject.mark);
    return AddGpaBatchLogic(&subject, 1);
}

static inline void ClearGpaLogic(void) {
    FreeGpaHistoryMemory();
    SaveGpaHistoryToFile();
}

static inline void FreeGpaMemory(void) {
    FreeGpaHistoryMemory();
    free(subList);
    subList = NULL;
    subCapacity = 0;
}
