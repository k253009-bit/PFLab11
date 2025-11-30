#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 200

typedef struct{
    int roll;
    char name[50];
    int m1, m2, m3;
    float percent;
    char grade[3];
} Student;

Student students[MAX];
int count = 0;

void toLowerStr(char str[]){
    for (int i = 0; str[i]; i++)
        str[i] = tolower(str[i]);
}

float calcPercent(Student *s){
    return (s->m1 + s->m2 + s->m3) / 3.0;
}

void assignGrade(Student *s){
    if (s->percent >= 90) strcpy(s->grade, "A+");
    else if (s->percent >= 80) strcpy(s->grade, "A");
    else if (s->percent >= 70) strcpy(s->grade, "B+");
    else if (s->percent >= 60) strcpy(s->grade, "B");
    else if (s->percent >= 50) strcpy(s->grade, "C");
    else strcpy(s->grade, "F");
}

void addStudent(){
    if (count >= MAX){
        printf("Student limit reached.\n");
        return;
    }

    Student s;

    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);
    getchar();

    printf("Enter Name: ");
    gets(s.name);

    do{
        printf("Enter Marks 1 (0-100): ");
        scanf("%d", &s.m1);
    } while (s.m1 < 0 || s.m1 > 100);

    do{
        printf("Enter Marks 2 (0-100): ");
        scanf("%d", &s.m2);
    } while (s.m2 < 0 || s.m2 > 100);

    do{
        printf("Enter Marks 3 (0-100): ");
        scanf("%d", &s.m3);
    } while (s.m3 < 0 || s.m3 > 100);

    s.percent = calcPercent(&s);
    assignGrade(&s);

    students[count++] = s;

    printf("Student Added Successfully!\n");
}

void displayStudents(){
    if (count == 0){
        printf("No students available.\n");
        return;
    }

    printf("\nRoll\tName\tM1\tM2\tM3\tPercent\tGrade\n");
    for (int i = 0; i < count; i++){
        printf("%d\t%s\t%d\t%d\t%d\t%.2f\t%s\n",
               students[i].roll, students[i].name,
               students[i].m1, students[i].m2, students[i].m3,
               students[i].percent, students[i].grade);
    }
}

void searchByRoll(){
    int roll;
    printf("Enter Roll Number to Search: ");
    scanf("%d", &roll);

    for (int i = 0; i < count; i++){
        if (students[i].roll == roll){
            printf("Found: %s | %.2f%% | Grade %s\n",
                   students[i].name, students[i].percent, students[i].grade);
            return;
        }
    }
    printf("Student Not Found.\n");
}

void searchByName(){
    char key[50], tempName[50];
    printf("Enter Name to Search: ");
    getchar();
    gets(key);

    toLowerStr(key);

    for (int i = 0; i < count; i++){
        strcpy(tempName, students[i].name);
        toLowerStr(tempName);

        if (strstr(tempName, key)){
            printf("Found: Roll %d | %s | %.2f%% | %s\n",
                   students[i].roll, students[i].name,
                   students[i].percent, students[i].grade);
        }
    }
}

void findByGrade(){
    char g[3];
    printf("Enter Grade to Search (A+, A, B+, B, C, F): ");
    scanf("%s", g);

    for (int i = 0; i < count; i++){
        if (strcmp(students[i].grade, g) == 0){
            printf("%d %s %.2f%%\n",
                   students[i].roll,
                   students[i].name,
                   students[i].percent);
        }
    }
}

void classAverage(){
    float sum = 0, avg;
    for (int i = 0; i < count; i++)
        sum += students[i].percent;

    avg = sum / count;
    printf("Class Average = %.2f%%\n", avg);

    printf("\nAbove Average:\n");
    for (int i = 0; i < count; i++)
        if (students[i].percent > avg)
            printf("%s %.2f%%\n", students[i].name, students[i].percent);

    printf("\nBelow Average:\n");
    for (int i = 0; i < count; i++)
        if (students[i].percent <= avg)
            printf("%s %.2f%%\n", students[i].name, students[i].percent);
}

void rankStudents(){
    Student temp;

    for (int i = 0; i < count - 1; i++){
        for (int j = i + 1; j < count; j++){
            if (students[i].percent < students[j].percent){
                temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }

    printf("\nRank\tRoll\tName\tPercent\n");
    for (int i = 0; i < count; i++){
        printf("%d\t%d\t%s\t%.2f\n",
               i + 1,
               students[i].roll,
               students[i].name,
               students[i].percent);
    }
}

int main(){
    int choice;

    do{
        printf("\n----- Student Record System -----\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search by Roll\n");
        printf("4. Search by Name\n");
        printf("5. Find by Grade\n");
        printf("6. Class Average\n");
        printf("7. Display Ranks\n");
        printf("0. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice){
        case 1: addStudent(); break;
        case 2: displayStudents(); break;
        case 3: searchByRoll(); break;
        case 4: searchByName(); break;
        case 5: findByGrade(); break;
        case 6: classAverage(); break;
        case 7: rankStudents(); break;
        case 0: printf("Exiting...\n"); break;
        default: printf("Invalid Choice!\n");
        }

    } while (choice != 0);

    return 0;
}
