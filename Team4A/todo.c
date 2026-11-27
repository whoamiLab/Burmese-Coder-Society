
#include <stdio.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_LENGTH 256

// �^�X�N���Ǘ�����\����
typedef struct {
    int id;
    char description[MAX_LENGTH];
} Task;

// �^�X�N��ۑ�����z��
Task todoList[MAX_TASKS];
int taskCount = 0;
int nextId = 1;

// ���͂̎c�������
void clearInputBuffer() {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        // ���͂̎c���ǂݔ�΂�
    }
}

// �t�@�C���Ƀ^�X�N��ۑ�����
void saveTasks() {
    FILE* fp;

    fp = fopen("tasks.txt", "w");

    if (fp == NULL) {
        printf("�G���[: �t�@�C����ۑ��ł��܂���B\n");
        return;
    }

    for (int i = 0; i < taskCount; i++) {
        fprintf(fp, "%d %s\n",
            todoList[i].id,
            todoList[i].description);
    }

    fclose(fp);

    printf("�^�X�N���t�@�C���ɕۑ����܂����B\n");
}

// �t�@�C������^�X�N��ǂݍ���
void loadTasks() {
    FILE* fp;
    char line[MAX_LENGTH + 20];
    int id;
    int maxId = 0;

    fp = fopen("tasks.txt", "r");

    // �t�@�C�����܂����݂��Ȃ��ꍇ
    if (fp == NULL) {
        printf("�ۑ��t�@�C��������܂���B�V�����J�n���܂��B\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {

        if (taskCount >= MAX_TASKS) {
            break;
        }

        // ID�ƃ^�X�N�̓��e��ǂݍ���
        if (sscanf(line, "%d %255[^\n]",
            &id,
            todoList[taskCount].description) == 2) {

            todoList[taskCount].id = id;

            if (id > maxId) {
                maxId = id;
            }

            taskCount++;
        }
    }

    fclose(fp);

    nextId = maxId + 1;

    printf("%d���̃^�X�N��ǂݍ��݂܂����B\n", taskCount);
}

// 4. �\��
void displayTasks() {
    if (taskCount == 0) {
        printf("\n���݁A�o�^����Ă���^�X�N�͂���܂���B\n");
        return;
    }

    printf("\n--- Todo���X�g ---\n");

    for (int i = 0; i < taskCount; i++) {
        printf("[%d] %s\n",
            todoList[i].id,
            todoList[i].description);
    }

    printf("------------------\n");
}

// 1. �ǉ�
void addTask() {
    if (taskCount >= MAX_TASKS) {
        printf("�G���[: �^�X�N�̏���ɒB���܂����B\n");
        return;
    }

    printf("�ǉ�����^�X�N�̓��e����͂��Ă�������: ");

    if (scanf(" %255[^\n]",
        todoList[taskCount].description) != 1) {
        printf("�^�X�N�̓��e����͂��Ă��������B\n");
        clearInputBuffer();
        return;
    }

    todoList[taskCount].id = nextId;
    nextId++;
    taskCount++;

    saveTasks();

    printf("�^�X�N��ǉ����܂����B\n");
}

// 2. �폜
void deleteTask() {
    int id;
    int found = 0;

    displayTasks();

    if (taskCount == 0) {
        return;
    }

    printf("�폜����^�X�N��ID����͂��Ă�������: ");

    if (scanf("%d", &id) != 1) {
        printf("���l����͂��Ă��������B\n");
        clearInputBuffer();
        return;
    }

    for (int i = 0; i < taskCount; i++) {
        if (todoList[i].id == id) {
            found = 1;

            // ���̃^�X�N��O�Ɉړ�����
            for (int j = i; j < taskCount - 1; j++) {
                todoList[j] = todoList[j + 1];
            }

            taskCount--;

            saveTasks();

            printf("�^�X�N���폜���܂����B\n");
            break;
        }
    }

    if (found == 0) {
        printf("�G���[: �w�肳�ꂽID��������܂���B\n");
    }
}

// 3. �X�V
void updateTask() {
    int id;

    displayTasks();

    if (taskCount == 0) {
        return;
    }

    printf("�X�V����^�X�N��ID����͂��Ă�������: ");

    if (scanf("%d", &id) != 1) {
        printf("���l����͂��Ă��������B\n");
        clearInputBuffer();
        return;
    }

    for (int i = 0; i < taskCount; i++) {
        if (todoList[i].id == id) {

            printf("�V�������e����͂��Ă�������: ");

            if (scanf(" %255[^\n]",
                todoList[i].description) != 1) {
                printf("�^�X�N�̓��e����͂��Ă��������B\n");
                clearInputBuffer();
                return;
            }

            saveTasks();

            printf("�^�X�N���X�V���܂����B\n");
            return;
        }
    }

    printf("�G���[: �w�肳�ꂽID��������܂���B\n");
}

int main() {
    int choice;

    // �N�����ɕۑ��t�@�C����ǂݍ���
    loadTasks();

    while (1) {
        printf("\n=== Todo���X�g ���j���[ ===\n");
        printf("1. �ǉ� (�^�X�N���L�^)\n");
        printf("2. �폜 (�^�X�N������)\n");
        printf("3. �X�V (�^�X�N��ύX)\n");
        printf("4. �\�� (�^�X�N�ꗗ��\��)\n");
        printf("5. �I��\n");
        printf("�g�������ԍ���I��ł�������: ");

        if (scanf("%d", &choice) != 1) {
            printf("���l����͂��Ă��������B\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
        case 1:
            addTask();
            break;

        case 2:
            deleteTask();
            break;

        case 3:
            updateTask();
            break;

        case 4:
            displayTasks();
            break;

        case 5:
            printf("Todo���X�g���I�����܂��B\n");
            return 0;

        default:
            printf("1�`5�̔ԍ�����͂��Ă��������B\n");
            break;
        }
    }

    return 0;
}