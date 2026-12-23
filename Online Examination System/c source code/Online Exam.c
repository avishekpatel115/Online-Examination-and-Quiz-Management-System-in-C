
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100
#define NAME 50

union Answer
{
    int mcq;
    int trueFalse;
};

struct Question
{
    char question[200];
    char options[4][100];
    int type;
    union Answer correctAnswer;
};

struct Student
{
    char name[NAME];
    int rollNo;
};

struct ExamResult
{
    char name[NAME];
    int rollNo;
    int score;
    int total;
    float percentage;
};

struct StudentResponse
{
    int rollNo;
    int questionNo;
    int answer;
    int correct;
};

extern int totalQuestions;
int totalQuestions = 0;

void readLine(char str[], int size);
int readInt(void);
int loadQuestions(struct Question q[]);
void adminMenu(void);
void addQuestion(void);
void displayAllQuestions(void);
void studentMenu(void);
void displayQuestion(struct Question *q, int n);
int evaluateAnswer(struct Question *q, int answer);
int calculateScore(struct Question *q, int *answers, int n);
void displayResult(struct ExamResult *r);
void viewResults(void);

void readLine(char str[], int size)
{
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

int readInt(void)
{
    char input[50];
    int value;
    char extra;

    readLine(input, sizeof(input));

    if (sscanf(input, "%d %c", &value, &extra) != 1)
        return -1;

    return value;
}

int loadQuestions(struct Question q[])
{
    FILE *fp;
    int count = 0;

    fp = fopen("questions.dat", "rb");

    if (fp == NULL)
        return 0;

    while (count < MAX &&
           fread(&q[count], sizeof(struct Question), 1, fp) == 1)
    {
        count++;
    }

    fclose(fp);
    return count;
}

void adminMenu(void)
{
    char password[50];
    int choice;

    printf("\nEnter Admin Password: ");
    readLine(password, sizeof(password));

    if (strcmp(password, "admin123") != 0)
    {
        printf("\nIncorrect Password!\n");
        return;
    }

    do
    {
        printf("\n========== ADMIN PANEL ==========\n");
        printf("1. Add Question\n");
        printf("2. View All Questions\n");
        printf("3. Back to Main Menu\n");
        printf("Enter Choice: ");

        choice = readInt();

        switch (choice)
        {
            case 1:
                addQuestion();
                break;

            case 2:
                displayAllQuestions();
                break;

            case 3:
                printf("\nReturning to Main Menu...\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 3);
}

void addQuestion(void)
{
    struct Question q;
    struct Question temp[MAX];

    FILE *fp;
    int i;
    int count;

    count = loadQuestions(temp);

    if (count >= MAX)
    {
        printf("\nQuestion limit reached!\n");
        return;
    }

    printf("\nSelect Question Type:\n");
    printf("1. Multiple Choice\n");
    printf("2. True or False\n");
    printf("Enter Choice: ");

    q.type = readInt();

    if (q.type != 1 && q.type != 2)
    {
        printf("\nInvalid Question Type!\n");
        return;
    }

    printf("\nEnter Question: ");
    readLine(q.question, sizeof(q.question));

    if (strlen(q.question) == 0)
    {
        printf("\nQuestion cannot be empty!\n");
        return;
    }

    if (q.type == 1)
    {
        for (i = 0; i < 4; i++)
        {
            printf("Enter Option %d: ", i + 1);
            readLine(q.options[i], sizeof(q.options[i]));
        }

        printf("Enter Correct Option (1-4): ");
        q.correctAnswer.mcq = readInt();

        if (q.correctAnswer.mcq < 1 ||
            q.correctAnswer.mcq > 4)
        {
            printf("\nInvalid Correct Option!\n");
            return;
        }
    }
    else
    {
        printf("Enter Correct Answer (1=True, 2=False): ");
        q.correctAnswer.trueFalse = readInt();

        if (q.correctAnswer.trueFalse != 1 &&
            q.correctAnswer.trueFalse != 2)
        {
            printf("\nInvalid Answer!\n");
            return;
        }
    }

    fp = fopen("questions.dat", "ab");

    if (fp == NULL)
    {
        printf("\nFile Opening Error!\n");
        return;
    }

    fwrite(&q, sizeof(struct Question), 1, fp);

    fclose(fp);

    printf("\nQuestion Added Successfully!\n");
}

void displayAllQuestions(void)
{
    struct Question q[MAX];
    int i;

    totalQuestions = loadQuestions(q);

    if (totalQuestions == 0)
    {
        printf("\nNo Questions Available!\n");
        return;
    }

    printf("\n========== QUESTION BANK ==========\n");

    for (i = 0; i < totalQuestions; i++)
    {
        displayQuestion(&q[i], i + 1);
    }

    printf("\nTotal Questions: %d\n", totalQuestions);
}

void displayQuestion(struct Question *q, int n)
{
    int i;

    printf("\n----------------------------------\n");
    printf("Question %d: %s\n", n, q->question);

    if (q->type == 1)
    {
        for (i = 0; i < 4; i++)
        {
            printf("%d. %s\n", i + 1, q->options[i]);
        }
    }
    else
    {
        printf("1. True\n");
        printf("2. False\n");
    }
}

int evaluateAnswer(struct Question *q, int answer)
{
    if (q->type == 1)
        return answer == q->correctAnswer.mcq;

    return answer == q->correctAnswer.trueFalse;
}

int calculateScore(struct Question *q, int *answers, int n)
{
    int score = 0;
    register int i;

    for (i = 0; i < n; i++)
    {
        if (evaluateAnswer(&q[i], answers[i]))
        {
            score++;
        }
    }

    return score;
}

void studentMenu(void)
{
    struct Question questions[MAX];
    struct Student student;
    struct ExamResult result;
    struct StudentResponse response;

    int answers[MAX];
    int i;
    auto int tempScore = 0;
    static int attemptCount = 0;

    FILE *fp;
    FILE *responseFile;

    extern int totalQuestions;

    totalQuestions = loadQuestions(questions);

    if (totalQuestions == 0)
    {
        printf("\nNo Examination Available!\n");
        return;
    }

    printf("\n========== STUDENT DETAILS ==========\n");

    printf("Enter Student Name: ");
    readLine(student.name, sizeof(student.name));

    printf("Enter Roll Number: ");
    student.rollNo = readInt();

    if (strlen(student.name) == 0 || student.rollNo <= 0)
    {
        printf("\nInvalid Student Details!\n");
        return;
    }

    printf("\n========== START EXAMINATION ==========\n");

    for (i = 0; i < totalQuestions; i++)
    {
        displayQuestion(&questions[i], i + 1);

        printf("Enter Your Answer: ");
        answers[i] = readInt();

        if (questions[i].type == 1)
        {
            if (answers[i] < 1 || answers[i] > 4)
                answers[i] = 0;
        }
        else
        {
            if (answers[i] < 1 || answers[i] > 2)
                answers[i] = 0;
        }
    }

    tempScore = calculateScore(
        questions, answers, totalQuestions
    );

    result.score = tempScore;
    result.total = totalQuestions;
    result.rollNo = student.rollNo;

    strcpy(result.name, student.name);

    result.percentage =
        (float)result.score / result.total * 100;

    responseFile = fopen("responses.dat", "ab");

    if (responseFile != NULL)
    {
        for (i = 0; i < totalQuestions; i++)
        {
            response.rollNo = student.rollNo;
            response.questionNo = i + 1;
            response.answer = answers[i];

            response.correct =
                evaluateAnswer(&questions[i], answers[i]);

            fwrite(&response, sizeof(response), 1, responseFile);
        }

        fclose(responseFile);
    }
    else
    {
        printf("\nUnable to save student responses!\n");
    }

    displayResult(&result);

    fp = fopen("results.dat", "ab");

    if (fp != NULL)
    {
        fwrite(&result, sizeof(result), 1, fp);
        fclose(fp);

        printf("\nResult Saved Successfully!\n");
    }
    else
    {
        printf("\nUnable to Save Result!\n");
    }

    attemptCount++;

    printf("\nTotal Attempts in This Session: %d\n",
           attemptCount);
}

void displayResult(struct ExamResult *r)
{
    printf("\n====================================\n");
    printf("         EXAMINATION RESULT\n");
    printf("====================================\n");

    printf("Student Name : %s\n", r->name);
    printf("Roll Number  : %d\n", r->rollNo);

    printf("Total Marks  : %d/%d\n", r->score, r->total);

    printf("Percentage   : %.2f%%\n", r->percentage);

    if (r->percentage >= 90)
        printf("Grade        : A+\n");
    else if (r->percentage >= 75)
        printf("Grade        : A\n");
    else if (r->percentage >= 60)
        printf("Grade        : B\n");
    else if (r->percentage >= 40)
        printf("Grade        : C\n");
    else
        printf("Grade        : Fail\n");

    printf("====================================\n");
}

void viewResults(void)
{
    struct ExamResult result;
    FILE *fp;
    int count = 0;

    fp = fopen("results.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo Results Available!\n");
        return;
    }

    printf("\n========== PERFORMANCE REPORT ==========\n");

    while (fread(&result, sizeof(result), 1, fp) == 1)
    {
        count++;
        displayResult(&result);
    }

    if (count == 0)
        printf("\nNo Results Found!\n");

    printf("\nTotal Completed Examinations: %d\n", count);

    fclose(fp);
}

int main(void)
{
    int choice;

    do
    {
        printf("\n========================================\n");
        printf("   ONLINE EXAMINATION AND QUIZ SYSTEM\n");
        printf("========================================\n");

        printf("1. Admin Login\n");
        printf("2. Student Examination\n");
        printf("3. View Performance Reports\n");
        printf("4. Exit\n");

        printf("\nEnter Your Choice: ");
        choice = readInt();

        switch (choice)
        {
            case 1:
                adminMenu();
                break;

            case 2:
                studentMenu();
                break;

            case 3:
                viewResults();
                break;

            case 4:
                printf("\nThank You for Using the System!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 4);

    return 0;
}

