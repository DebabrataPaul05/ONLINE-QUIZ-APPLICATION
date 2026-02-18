#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_Q 50
#define MAX_LEN 200

typedef struct 
{
    char question[MAX_LEN];
    char options[4][MAX_LEN];
    int correct;
    int timeLimit;
} Question;



void registerTeacher() 
{
    FILE *fp = fopen("teachers.txt", "a+");
    char id[20], name[50], dept[50], line[200];
    int exists = 0;

    printf("Enter Unique Teacher ID: ");
    fgets(id, 20, stdin);
    id[strcspn(id, "\n")] = 0;

    rewind(fp);
    while (fgets(line, sizeof(line), fp)) 
	{
        if (strstr(line, id)) 
		{
            exists = 1;
            break;
        }
    }

    if (exists) 
	{
        printf("Teacher ID already exists!\n");
        fclose(fp);
        return;
    }

    printf("Enter Name: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter Department: ");
    fgets(dept, 50, stdin);
    dept[strcspn(dept, "\n")] = 0;

    fprintf(fp, "%s|%s|%s\n", id, name, dept);
    fclose(fp);

    printf("Teacher registered successfully!\n");
}



int verifyTeacher(char *id) 
{
    FILE *fp = fopen("teachers.txt", "r");
    char line[200];

    if (!fp) return 0;

    while (fgets(line, sizeof(line), fp)) 
	{
        if (strstr(line, id)) 
		{
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}



void createPaper() 
{
    char teacherID[20], subject[50], subjectCode[20], paperCode[20];
    char fileName[30];

    printf("Enter Teacher ID: ");
    fgets(teacherID, 20, stdin);
    teacherID[strcspn(teacherID, "\n")] = 0;

    if (!verifyTeacher(teacherID)) 
	{
        printf("Invalid Teacher ID!\n");
        return;
    }

    printf("Enter Subject Name: ");
    fgets(subject, 50, stdin);
    subject[strcspn(subject, "\n")] = 0;

    printf("Enter Subject Code: ");
    fgets(subjectCode, 20, stdin);
    subjectCode[strcspn(subjectCode, "\n")] = 0;

    printf("Enter Special Paper Code: ");
    fgets(paperCode, 20, stdin);
    paperCode[strcspn(paperCode, "\n")] = 0;

    sprintf(fileName, "%s.txt", paperCode);

    FILE *meta = fopen("papers.txt", "a");
    fprintf(meta, "%s|%s|%s|%s|%s\n",
            paperCode, subject, subjectCode, teacherID, fileName);
    fclose(meta);

    FILE *fp = fopen(fileName, "w");
    int n;

    printf("Enter number of questions: ");
    scanf("%d", &n);
    getchar();

    fprintf(fp, "%d\n", n);

    for (int i = 0; i < n; i++) 
	{
        Question q;

        printf("\nQuestion %d:\n", i + 1);
        fgets(q.question, MAX_LEN, stdin);
        q.question[strcspn(q.question, "\n")] = 0;
        fprintf(fp, "%s\n", q.question);

        for (int j = 0; j < 4; j++) 
		{
            printf("Option %d: ", j + 1);
            fgets(q.options[j], MAX_LEN, stdin);
            q.options[j][strcspn(q.options[j], "\n")] = 0;
            fprintf(fp, "%s\n", q.options[j]);
        }

        printf("Correct option (1-4): ");
        scanf("%d", &q.correct);

        printf("Time limit (seconds): ");
        scanf("%d", &q.timeLimit);
        getchar();

        fprintf(fp, "%d %d\n", q.correct, q.timeLimit);
    }

    fclose(fp);
    printf("Question paper created successfully!\n");
}



void studentMode() {
    char name[50], roll[30], dept[50], paperCode[20];
    char line[200], fileName[30];
    int found = 0;

    printf("Enter Name: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter Roll No: ");
    fgets(roll, 30, stdin);
    roll[strcspn(roll, "\n")] = 0;

    printf("Enter Department: ");
    fgets(dept, 50, stdin);
    dept[strcspn(dept, "\n")] = 0;

    printf("Enter Special Paper Code: ");
    fgets(paperCode, 20, stdin);
    paperCode[strcspn(paperCode, "\n")] = 0;

    FILE *meta = fopen("papers.txt", "r");
    if (!meta) {
        printf("No papers available.\n");
        return;
    }

    while (fgets(line, sizeof(line), meta)) {
        if (strstr(line, paperCode)) {
            sscanf(line, "%*[^|]|%*[^|]|%*[^|]|%*[^|]|%s", fileName);
            found = 1;
            break;
        }
    }
    fclose(meta);

    if (!found) {
        printf("Invalid paper code!\n");
        return;
    }

    FILE *fp = fopen(fileName, "r");
    FILE *res = fopen("results.txt", "a");

    int n, score = 0;
    Question q[MAX_Q];
    int ans[MAX_Q];

    fscanf(fp, "%d\n", &n);

    for (int i = 0; i < n; i++) {
        fgets(q[i].question, MAX_LEN, fp);
        q[i].question[strcspn(q[i].question, "\n")] = 0;

        for (int j = 0; j < 4; j++) {
            fgets(q[i].options[j], MAX_LEN, fp);
            q[i].options[j][strcspn(q[i].options[j], "\n")] = 0;
        }

        fscanf(fp, "%d %d\n", &q[i].correct, &q[i].timeLimit);

        printf("\nQ%d: %s\n", i + 1, q[i].question);
        for (int j = 0; j < 4; j++)
            printf("%d. %s\n", j + 1, q[i].options[j]);

        time_t start = time(NULL);
        printf("Your answer (1-4): ");
        scanf("%d", &ans[i]);
        time_t end = time(NULL);

        if ((end - start) <= q[i].timeLimit && ans[i] == q[i].correct)
            score++;
        else if ((end - start) > q[i].timeLimit)
            ans[i] = -1;   // mark time-up
    }

    fprintf(res, "Name:%s | Roll:%s | Dept:%s | Score:%d/%d\n",
            name, roll, dept, score, n);

    fclose(fp);
    fclose(res);



    printf("\n--- RESULT ---\n");
    printf("Score: %d/%d\n", score, n);

    printf("\nCorrect Answers for Wrong Questions:\n");

    for (int i = 0; i < n; i++) {
        if (ans[i] != q[i].correct) {
            printf("\nQ%d: %s\n", i + 1, q[i].question);
            printf("Correct Answer: %d. %s\n",
                   q[i].correct,
                   q[i].options[q[i].correct - 1]);
        }
    }
}




int main() 
{
    int choice;

    printf("\n--- EXAM SYSTEM ---\n");
    printf("1. Register as Teacher\n");
    printf("2. Teacher Login (Create Paper)\n");
    printf("3. Student Entry\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    getchar();

    switch (choice) 
	{
        case 1: registerTeacher(); break;
        case 2: createPaper(); break;
        case 3: studentMode(); break;
        default: printf("Invalid choice!\n");
    }

    return 0;
}

