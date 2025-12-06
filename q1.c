#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char name[100];
    int roll;
    int m1, m2, m3;
    float pct;
    char grade[3];
};

void assignGrade(struct Student *s) {
    if (s->pct >= 90) strcpy(s->grade, "A+");
    else if (s->pct >= 80) strcpy(s->grade, "A");
    else if (s->pct >= 70) strcpy(s->grade, "B+");
    else if (s->pct >= 60) strcpy(s->grade, "B");
    else if (s->pct >= 50) strcpy(s->grade, "C");
    else strcpy(s->grade, "F");
}

void sortByPercentage(struct Student *s, int n) {
    int i, j;
    struct Student temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (s[j].pct < s[j+1].pct) {
                temp = s[j];
                s[j] = s[j+1];
                s[j+1] = temp;
            }
        }
    }
}

int main() {
    int n, i, found, choice, rollQuery, len;
    float sum, avg;
    char gradeQuery[3], nameQuery[100];
    struct Student *s;

    printf("Enter number of students: ");
    scanf("%d", &n);
    getchar();

    s = malloc(n * sizeof(struct Student));
    if (s == NULL) return 1;

    for (i = 0; i < n; i++) {
        printf("Enter name: ");
        fgets(s[i].name, 100, stdin);
        len = strlen(s[i].name);
        if (s[i].name[len - 1] == '\n') s[i].name[len - 1] = '\0';

        printf("Enter roll number: ");
        scanf("%d", &s[i].roll);

        printf("Enter marks in 3 subjects: ");
        scanf("%d %d %d", &s[i].m1, &s[i].m2, &s[i].m3);
        getchar();

        while (s[i].m1 < 0 || s[i].m1 > 100 || s[i].m2 < 0 || s[i].m2 > 100 || s[i].m3 < 0 || s[i].m3 > 100) {
            printf("Invalid marks. Enter again: ");
            scanf("%d %d %d", &s[i].m1, &s[i].m2, &s[i].m3);
            getchar();
        }

        s[i].pct = (s[i].m1 + s[i].m2 + s[i].m3) / 3.0f;
        assignGrade(&s[i]);
    }

    sum = 0;
    for (i = 0; i < n; i++) sum += s[i].pct;
    avg = sum / n;

    sortByPercentage(s, n);

    while (1) {
        printf("\n1. Display All\n2. Find by Grade\n3. Above Average\n4. Below Average\n5. Search by Roll\n6. Search by Name\n7. Display Rank List\n8. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            for (i = 0; i < n; i++)
                printf("%s | Roll: %d | %.2f%% | %s\n", s[i].name, s[i].roll, s[i].pct, s[i].grade);
        }

        else if (choice == 2) {
            printf("Enter grade: ");
            fgets(gradeQuery, 3, stdin);
            getchar();
            found = 0;
            for (i = 0; i < n; i++) {
                if (strcmp(s[i].grade, gradeQuery) == 0) {
                    printf("%s | Roll: %d | %.2f%% | %s\n", s[i].name, s[i].roll, s[i].pct, s[i].grade);
                    found = 1;
                }
            }
            if (!found) printf("No student found.\n");
        }

        else if (choice == 3) {
            for (i = 0; i < n; i++)
                if (s[i].pct > avg)
                    printf("%s | Roll: %d | %.2f%% | %s\n", s[i].name, s[i].roll, s[i].pct, s[i].grade);
        }

        else if (choice == 4) {
            for (i = 0; i < n; i++)
                if (s[i].pct < avg)
                    printf("%s | Roll: %d | %.2f%% | %s\n", s[i].name, s[i].roll, s[i].pct, s[i].grade);
        }

        else if (choice == 5) {
            printf("Enter roll number: ");
            scanf("%d", &rollQuery);
            getchar();
            found = 0;
            for (i = 0; i < n; i++) {
                if (s[i].roll == rollQuery) {
                    printf("%s | Roll: %d | %.2f%% | %s\n", s[i].name, s[i].roll, s[i].pct, s[i].grade);
                    found = 1;
                }
            }
            if (!found) printf("No student found.\n");
        }

        else if (choice == 6) {
            printf("Enter name: ");
            fgets(nameQuery, 100, stdin);
            len = strlen(nameQuery);
            if (nameQuery[len - 1] == '\n') nameQuery[len - 1] = '\0';
            found = 0;
            for (i = 0; i < n; i++) {
                if (strcmp(s[i].name, nameQuery) == 0) {
                    printf("%s | Roll: %d | %.2f%% | %s\n", s[i].name, s[i].roll, s[i].pct, s[i].grade);
                    found = 1;
                }
            }
            if (!found) printf("No student found.\n");
        }

        else if (choice == 7) {
            for (i = 0; i < n; i++)
                printf("Rank %d: %s | %.2f%% | %s\n", i + 1, s[i].name, s[i].pct, s[i].grade);
        }

        else if (choice == 8) break;
    }

    free(s);
    return 0;
}

