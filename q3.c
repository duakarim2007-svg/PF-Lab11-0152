#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Employee {
    int id;
    char name[100];
    char dept[20];
    char desig[20];
    float salary;
    int joinDay, joinMonth, joinYear;
    char phone[20];
    char email[50];
};

int calcExperience(struct Employee e) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    int years = tm.tm_year + 1900 - e.joinYear;
    if (tm.tm_mon + 1 < e.joinMonth || (tm.tm_mon + 1 == e.joinMonth && tm.tm_mday < e.joinDay)) years--;
    return years;
}

int main() {
    int n, i, choice, exp, j;
    struct Employee *emp;
    char query[20];

    printf("Enter number of employees: ");
    scanf("%d", &n);
    getchar();

    emp = malloc(n * sizeof(struct Employee));

    for (i = 0; i < n; i++) {
        printf("Enter ID: ");
        scanf("%d", &emp[i].id);
        getchar();

        printf("Enter name: ");
        fgets(emp[i].name, 100, stdin);
        int len = strlen(emp[i].name);
        if (emp[i].name[len - 1] == '\n') emp[i].name[len - 1] = '\0';

        printf("Enter department (IT/HR/Finance/Marketing/Operations): ");
        fgets(emp[i].dept, 20, stdin);
        len = strlen(emp[i].dept);
        if (emp[i].dept[len - 1] == '\n') emp[i].dept[len - 1] = '\0';

        printf("Enter designation (Intern/Junior/Senior/Manager/Director): ");
        fgets(emp[i].desig, 20, stdin);
        len = strlen(emp[i].desig);
        if (emp[i].desig[len - 1] == '\n') emp[i].desig[len - 1] = '\0';

        printf("Enter salary: ");
        scanf("%f", &emp[i].salary);

        printf("Enter joining date (DD MM YYYY): ");
        scanf("%d %d %d", &emp[i].joinDay, &emp[i].joinMonth, &emp[i].joinYear);
        getchar();

        printf("Enter phone: ");
        fgets(emp[i].phone, 20, stdin);
        len = strlen(emp[i].phone);
        if (emp[i].phone[len - 1] == '\n') emp[i].phone[len - 1] = '\0';

        printf("Enter email: ");
        fgets(emp[i].email, 50, stdin);
        len = strlen(emp[i].email);
        if (emp[i].email[len - 1] == '\n') emp[i].email[len - 1] = '\0';
    }

    while (1) {
        printf("\n1. Display All\n2. Department Stats\n3. Apply Appraisal\n4. Search by Department\n5. Search by Designation\n6. Search by Experience\n7. Promotion Eligibility\n8. Exit\nChoose: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            for (i = 0; i < n; i++)
                printf("%d | %s | %s | %s | %.2f | %02d-%02d-%04d | %s | %s | Exp: %d\n",
                       emp[i].id, emp[i].name, emp[i].dept, emp[i].desig, emp[i].salary,
                       emp[i].joinDay, emp[i].joinMonth, emp[i].joinYear, emp[i].phone, emp[i].email, calcExperience(emp[i]));
        }

        else if (choice == 2) {
            char depts[5][20] = {"IT","HR","Finance","Marketing","Operations"};
            for (i = 0; i < 5; i++) {
                float sum = 0;
                int count = 0;
                for (j = 0; j < n; j++) {
                    if (strcmp(emp[j].dept,depts[i])==0) {
                        sum += emp[j].salary;
                        count++;
                    }
                }
                if (count > 0) printf("%s Dept - Employees: %d | Avg Salary: %.2f\n", depts[i], count, sum/count);
            }
        }

        else if (choice == 3) {
            for (i = 0; i < n; i++) {
                float inc = 5 + rand()%11; 
                emp[i].salary += emp[i].salary * inc/100;
            }
            printf("Appraisal applied.\n");
        }

        else if (choice == 4) {
            printf("Enter department: ");
            fgets(query,20,stdin);
            int len=strlen(query); if(query[len-1]=='\n') query[len-1]='\0';
            for (i = 0; i < n; i++) if (strcmp(emp[i].dept,query)==0) printf("%d | %s | %.2f\n", emp[i].id, emp[i].name, emp[i].salary);
        }

        else if (choice == 5) {
            printf("Enter designation: ");
            fgets(query,20,stdin);
            int len=strlen(query); if(query[len-1]=='\n') query[len-1]='\0';
            for (i = 0; i < n; i++) if (strcmp(emp[i].desig,query)==0) printf("%d | %s | %.2f\n", emp[i].id, emp[i].name, emp[i].salary);
        }

        else if (choice == 6) {
            printf("Enter minimum experience in years: ");
            scanf("%d",&exp);
            getchar();
            for (i = 0; i < n; i++) if (calcExperience(emp[i])>=exp) printf("%d | %s | Exp: %d\n", emp[i].id, emp[i].name, calcExperience(emp[i]));
        }

        else if (choice == 7) {
            for (i = 0; i < n; i++) if (calcExperience(emp[i])>3) printf("%d | %s | Exp: %d\n", emp[i].id, emp[i].name, calcExperience(emp[i]));
        }

        else if (choice == 8) break;
    }

    free(emp);
    return 0;
}

