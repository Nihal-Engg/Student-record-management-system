/*
   STUDENT RECORD MANAGEMENT SYSTEM  -  C Micro Project, Div D2A
   Nihal Singh (56), Akshita Singh (54), Arav Rawlani (50)
   Stores marks and attendance of students, calculates results,
   and saves everything in the file students.txt.
*/
#include <stdio.h>
#include <string.h>
#define MAX 50                  // maximum number of students

// one position in every array = one student
int roll[MAX], maths[MAX], phy[MAX], cprog[MAX], att[MAX];
char name[MAX][30];
int count = 0;                  // number of students
int held = 0;                   // lectures held for the class

// asks until a whole number from min to max is typed
int readNum(char msg[], int min, int max)
{
    int n;
    printf("  %s: ", msg);
    while (scanf("%d", &n) != 1 || n < min || n > max) {
        while (getchar() != '\n');      // throw away the wrong input
        printf("  Invalid! Enter %d to %d: ", min, max);
    }
    return n;
}

// returns the position of a roll number, or -1 if not found
int findRoll(int r)
{
    int i;
    for (i = 0; i < count; i++)
        if (roll[i] == r) return i;
    return -1;
}

float percent(int i) { return (maths[i] + phy[i] + cprog[i]) / 3.0; }

float attPercent(int i)
{
    if (held == 0) return 100;          // no lectures taken yet
    return att[i] * 100.0 / held;
}

void printResult(int i)
{
    if (maths[i] < 40 || phy[i] < 40 || cprog[i] < 40) printf("FAIL");
    else if (percent(i) >= 75) printf("Distinction");
    else if (percent(i) >= 60) printf("First Class");
    else if (percent(i) >= 50) printf("Second Class");
    else printf("Pass Class");
}

// prints one student as a row of the table
void printRow(int i)
{
    printf("%-5d %-15s %4d %4d %4d %7.2f %6.1f%%  ", roll[i], name[i],
           maths[i], phy[i], cprog[i], percent(i), attPercent(i));
    printResult(i);
    if (attPercent(i) < 75) printf(" (Defaulter)");
    printf("\n");
}

// writes all students into the file
void saveFile()
{
    int i;
    FILE *fp = fopen("students.txt", "w");
    if (fp == NULL) return;
    fprintf(fp, "%d\n", held);
    for (i = 0; i < count; i++)
        fprintf(fp, "%d %d %d %d %d %s\n", roll[i], maths[i], phy[i], cprog[i], att[i], name[i]);
    fclose(fp);
}

// reads the students saved last time (if the file exists)
void loadFile()
{
    FILE *fp = fopen("students.txt", "r");
    if (fp == NULL) return;             // first run: no file yet
    if (fscanf(fp, "%d", &held) == 1)
        while (count < MAX && fscanf(fp, "%d %d %d %d %d %29[^\n]", &roll[count], &maths[count],
               &phy[count], &cprog[count], &att[count], name[count]) == 6)
            count++;
    fclose(fp);
}

int main()
{
    int choice, i, r, top, passed, low;
    float sum;

    loadFile();
    printf("===== STUDENT RECORD MANAGEMENT SYSTEM =====\n");
    printf("  %d student(s) loaded from file.\n", count);
    do {
        printf("\n1.Add  2.Display  3.Search  4.Update Marks  5.Delete\n");
        printf("6.Take Attendance  7.Class Report  8.Exit\n");
        choice = readNum("Enter your choice", 1, 8);

        switch (choice) {
        case 1:     // ADD
            if (count == MAX) { printf("  Sorry, no space.\n"); break; }
            r = readNum("Roll No.", 1, 9999);
            if (findRoll(r) != -1) { printf("  Roll No. %d already exists!\n", r); break; }
            roll[count] = r;
            printf("  Name: ");
            scanf(" %29[^\n]", name[count]);        // full name with spaces
            maths[count] = readNum("Maths  ", 0, 100);
            phy[count]   = readNum("Physics", 0, 100);
            cprog[count] = readNum("C Prog ", 0, 100);
            att[count] = 0;
            if (held > 0) att[count] = readNum("Lectures attended", 0, held);
            printf("  Added! %.2f%%, ", percent(count));
            printResult(count);
            printf("\n");
            count++;
            saveFile();
            break;

        case 2:     // DISPLAY
            if (count == 0) { printf("  No students yet.\n"); break; }
            printf("%-5s %-15s %4s %4s %4s %7s %7s  %s\n", "Roll", "Name", "Mat", "Phy", "C", "Perc", "Att", "Result");
            for (i = 0; i < count; i++) printRow(i);
            break;

        case 3:     // SEARCH
            i = findRoll(readNum("Roll No. to search", 1, 9999));
            if (i == -1) printf("  Student not found.\n");
            else printRow(i);
            break;

        case 4:     // UPDATE MARKS
            i = findRoll(readNum("Roll No. to update", 1, 9999));
            if (i == -1) { printf("  Student not found.\n"); break; }
            maths[i] = readNum("Maths  ", 0, 100);
            phy[i]   = readNum("Physics", 0, 100);
            cprog[i] = readNum("C Prog ", 0, 100);
            printf("  Updated!\n");
            printRow(i);
            saveFile();
            break;

        case 5:     // DELETE: move every later student one place up
            i = findRoll(readNum("Roll No. to delete", 1, 9999));
            if (i == -1) { printf("  Student not found.\n"); break; }
            printf("  %s deleted.\n", name[i]);
            for (; i < count - 1; i++) {
                roll[i] = roll[i + 1];  maths[i] = maths[i + 1];  phy[i] = phy[i + 1];
                cprog[i] = cprog[i + 1];  att[i] = att[i + 1];  strcpy(name[i], name[i + 1]);
            }
            count--;
            saveFile();
            break;

        case 6:     // TAKE ATTENDANCE
            if (count == 0) { printf("  No students yet.\n"); break; }
            held = readNum("Total lectures held", 1, 500);
            for (i = 0; i < count; i++) {
                printf("  %-15s", name[i]);
                att[i] = readNum("attended", 0, held);
            }
            printf("  Attendance saved.\n");
            saveFile();
            break;

        case 7:     // CLASS REPORT
            if (count == 0) { printf("  No students yet.\n"); break; }
            sum = 0; top = 0; passed = 0; low = 0;
            for (i = 0; i < count; i++) {
                sum = sum + percent(i);
                if (percent(i) > percent(top)) top = i;
                if (maths[i] >= 40 && phy[i] >= 40 && cprog[i] >= 40) passed++;
                if (attPercent(i) < 75) low++;
            }
            printf("  Students: %d   Average: %.2f%%   Passed: %d   Failed: %d\n",
                   count, sum / count, passed, count - passed);
            printf("  Topper: %s (%.2f%%)\n", name[top], percent(top));
            printf("  Defaulters (attendance below 75%%): %d\n", low);
            for (i = 0; i < count; i++)
                if (attPercent(i) < 75) printf("   - %s (%.1f%%)\n", name[i], attPercent(i));
            break;

        case 8:
            printf("  Data saved. Thank you!\n");
        }
    } while (choice != 8);
    return 0;
}
