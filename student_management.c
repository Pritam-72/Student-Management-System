#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define CREDENTIALS_FILE "credentials.txt"
#define STUDENTS_FILE "students.txt"

// Structure for Student
typedef struct {
    int id;
    char firstName[50];
    char lastName[50];
    int age;
    char branch[20];
    float cgpa;
} Student;

// Structure for User
typedef struct {
    char username[50];
    char password[50];
    char role[20];
} User;

// Function prototypes
int login(char *role);
void adminMenu();
void staffMenu();
void userMenu();
void guestMenu();
void addStudent();
void displayAllRecords();
void searchRecord();
void updateStudent();
void deleteStudent();
void clearInputBuffer();
void printHeader();
void printLine();

// Clear input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Print decorative header
void printHeader() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║          🎓 STUDENT MANAGEMENT SYSTEM 🎓                     ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
}

// Print decorative line
void printLine() {
    printf("──────────────────────────────────────────────────────────────────\n");
}

// Login function
int login(char *role) {
    char username[50], password[50];
    char fileUser[50], filePass[50], fileRole[20];
    FILE *fp;
    int found = 0;

    printf("\n┌─────────────────────────────────────┐\n");
    printf("│           LOGIN PORTAL              │\n");
    printf("└─────────────────────────────────────┘\n");
    
    printf("  Enter Username: ");
    scanf("%s", username);
    printf("  Enter Password: ");
    scanf("%s", password);

    fp = fopen(CREDENTIALS_FILE, "r");
    if (fp == NULL) {
        printf("\n  ❌ Error: Cannot open credentials file!\n");
        return 0;
    }

    while (fscanf(fp, "%s %s %s", fileUser, filePass, fileRole) != EOF) {
        if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
            strcpy(role, fileRole);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (found) {
        printf("\n  ✅ Login Successful! Welcome, %s (%s)\n", username, role);
    } else {
        printf("\n  ❌ Invalid credentials! Please try again.\n");
    }

    return found;
}

// Add new student
void addStudent() {
    Student s;
    FILE *fp;

    printf("\n┌─────────────────────────────────────┐\n");
    printf("│         ADD NEW STUDENT             │\n");
    printf("└─────────────────────────────────────┘\n");

    printf("  Enter Student ID: ");
    scanf("%d", &s.id);
    printf("  Enter First Name: ");
    scanf("%s", s.firstName);
    printf("  Enter Last Name: ");
    scanf("%s", s.lastName);
    printf("  Enter Age: ");
    scanf("%d", &s.age);
    printf("  Enter Branch (CSE/ECE/ME/EE/CE): ");
    scanf("%s", s.branch);
    printf("  Enter CGPA: ");
    scanf("%f", &s.cgpa);

    fp = fopen(STUDENTS_FILE, "a");
    if (fp == NULL) {
        printf("\n  ❌ Error: Cannot open students file!\n");
        return;
    }

    fprintf(fp, "%d %s %s %d %s %.2f\n", s.id, s.firstName, s.lastName, s.age, s.branch, s.cgpa);
    fclose(fp);

    printf("\n  ✅ Student added successfully!\n");
}

// Display all student records
void displayAllRecords() {
    Student s;
    FILE *fp;
    int count = 0;

    printf("\n┌─────────────────────────────────────────────────────────────────────────────┐\n");
    printf("│                          ALL STUDENT RECORDS                                │\n");
    printf("└─────────────────────────────────────────────────────────────────────────────┘\n");

    fp = fopen(STUDENTS_FILE, "r");
    if (fp == NULL) {
        printf("\n  ❌ Error: Cannot open students file!\n");
        return;
    }

    printf("\n  %-8s %-15s %-15s %-6s %-10s %-6s\n", "ID", "First Name", "Last Name", "Age", "Branch", "CGPA");
    printLine();

    while (fscanf(fp, "%d %s %s %d %s %f", &s.id, s.firstName, s.lastName, &s.age, s.branch, &s.cgpa) != EOF) {
        printf("  %-8d %-15s %-15s %-6d %-10s %-6.2f\n", s.id, s.firstName, s.lastName, s.age, s.branch, s.cgpa);
        count++;
    }
    fclose(fp);

    printLine();
    printf("  Total Students: %d\n", count);
}

// Search for a student record
void searchRecord() {
    int searchId;
    Student s;
    FILE *fp;
    int found = 0;

    printf("\n┌─────────────────────────────────────┐\n");
    printf("│         SEARCH STUDENT              │\n");
    printf("└─────────────────────────────────────┘\n");

    printf("  Enter Student ID to search: ");
    scanf("%d", &searchId);

    fp = fopen(STUDENTS_FILE, "r");
    if (fp == NULL) {
        printf("\n  ❌ Error: Cannot open students file!\n");
        return;
    }

    while (fscanf(fp, "%d %s %s %d %s %f", &s.id, s.firstName, s.lastName, &s.age, s.branch, &s.cgpa) != EOF) {
        if (s.id == searchId) {
            found = 1;
            printf("\n  ✅ Student Found!\n");
            printLine();
            printf("  ID:         %d\n", s.id);
            printf("  Name:       %s %s\n", s.firstName, s.lastName);
            printf("  Age:        %d\n", s.age);
            printf("  Branch:     %s\n", s.branch);
            printf("  CGPA:       %.2f\n", s.cgpa);
            printLine();
            break;
        }
    }
    fclose(fp);

    if (!found) {
        printf("\n  ❌ Student with ID %d not found!\n", searchId);
    }
}

// Update student details
void updateStudent() {
    int updateId;
    Student s;
    Student students[100];
    int count = 0, found = 0;
    FILE *fp;

    printf("\n┌─────────────────────────────────────┐\n");
    printf("│        UPDATE STUDENT               │\n");
    printf("└─────────────────────────────────────┘\n");

    printf("  Enter Student ID to update: ");
    scanf("%d", &updateId);

    fp = fopen(STUDENTS_FILE, "r");
    if (fp == NULL) {
        printf("\n  ❌ Error: Cannot open students file!\n");
        return;
    }

    // Read all students into array
    while (fscanf(fp, "%d %s %s %d %s %f", &students[count].id, students[count].firstName, 
           students[count].lastName, &students[count].age, students[count].branch, 
           &students[count].cgpa) != EOF) {
        if (students[count].id == updateId) {
            found = 1;
            printf("\n  Current Details:\n");
            printf("  ID: %d, Name: %s %s, Age: %d, Branch: %s, CGPA: %.2f\n",
                   students[count].id, students[count].firstName, students[count].lastName,
                   students[count].age, students[count].branch, students[count].cgpa);
            
            printf("\n  Enter New Details:\n");
            printf("  First Name: ");
            scanf("%s", students[count].firstName);
            printf("  Last Name: ");
            scanf("%s", students[count].lastName);
            printf("  Age: ");
            scanf("%d", &students[count].age);
            printf("  Branch: ");
            scanf("%s", students[count].branch);
            printf("  CGPA: ");
            scanf("%f", &students[count].cgpa);
        }
        count++;
    }
    fclose(fp);

    if (!found) {
        printf("\n  ❌ Student with ID %d not found!\n", updateId);
        return;
    }

    // Write all students back to file
    fp = fopen(STUDENTS_FILE, "w");
    if (fp == NULL) {
        printf("\n  ❌ Error: Cannot write to students file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %s %d %s %.2f\n", students[i].id, students[i].firstName,
                students[i].lastName, students[i].age, students[i].branch, students[i].cgpa);
    }
    fclose(fp);

    printf("\n  ✅ Student record updated successfully!\n");
}

// Delete student record
void deleteStudent() {
    int deleteId;
    Student students[100];
    int count = 0, found = 0;
    FILE *fp;

    printf("\n┌─────────────────────────────────────┐\n");
    printf("│        DELETE STUDENT               │\n");
    printf("└─────────────────────────────────────┘\n");

    printf("  Enter Student ID to delete: ");
    scanf("%d", &deleteId);

    fp = fopen(STUDENTS_FILE, "r");
    if (fp == NULL) {
        printf("\n  ❌ Error: Cannot open students file!\n");
        return;
    }

    // Read all students into array
    Student temp;
    while (fscanf(fp, "%d %s %s %d %s %f", &temp.id, temp.firstName, 
           temp.lastName, &temp.age, temp.branch, &temp.cgpa) != EOF) {
        if (temp.id == deleteId) {
            found = 1;
            printf("\n  Deleting: ID: %d, Name: %s %s\n", temp.id, temp.firstName, temp.lastName);
        } else {
            students[count++] = temp;
        }
    }
    fclose(fp);

    if (!found) {
        printf("\n  ❌ Student with ID %d not found!\n", deleteId);
        return;
    }

    // Write remaining students back to file
    fp = fopen(STUDENTS_FILE, "w");
    if (fp == NULL) {
        printf("\n  ❌ Error: Cannot write to students file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %s %d %s %.2f\n", students[i].id, students[i].firstName,
                students[i].lastName, students[i].age, students[i].branch, students[i].cgpa);
    }
    fclose(fp);

    printf("\n  ✅ Student record deleted successfully!\n");
}

// Admin Menu - Full access
void adminMenu() {
    int choice;

    while (1) {
        printf("\n╔══════════════════════════════════════╗\n");
        printf("║           ADMIN MENU                 ║\n");
        printf("╠══════════════════════════════════════╣\n");
        printf("║  1. Add New Student                  ║\n");
        printf("║  2. Display All Records              ║\n");
        printf("║  3. Search Record                    ║\n");
        printf("║  4. Update Student Details           ║\n");
        printf("║  5. Delete Student Record            ║\n");
        printf("║  6. Logout                           ║\n");
        printf("╚══════════════════════════════════════╝\n");
        printf("  Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAllRecords(); break;
            case 3: searchRecord(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: 
                printf("\n  👋 Logging out from Admin account...\n");
                return;
            default:
                printf("\n  ⚠️  Invalid choice! Please try again.\n");
        }
    }
}

// Staff Menu - Can add, view, search, update
void staffMenu() {
    int choice;

    while (1) {
        printf("\n╔══════════════════════════════════════╗\n");
        printf("║           STAFF MENU                 ║\n");
        printf("╠══════════════════════════════════════╣\n");
        printf("║  1. Add New Student                  ║\n");
        printf("║  2. Display All Records              ║\n");
        printf("║  3. Search Record                    ║\n");
        printf("║  4. Update Student Details           ║\n");
        printf("║  5. Logout                           ║\n");
        printf("╚══════════════════════════════════════╝\n");
        printf("  Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAllRecords(); break;
            case 3: searchRecord(); break;
            case 4: updateStudent(); break;
            case 5: 
                printf("\n  👋 Logging out from Staff account...\n");
                return;
            default:
                printf("\n  ⚠️  Invalid choice! Please try again.\n");
        }
    }
}

// User Menu - Can view and search only
void userMenu() {
    int choice;

    while (1) {
        printf("\n╔══════════════════════════════════════╗\n");
        printf("║            USER MENU                 ║\n");
        printf("╠══════════════════════════════════════╣\n");
        printf("║  1. Display All Records              ║\n");
        printf("║  2. Search Record                    ║\n");
        printf("║  3. Logout                           ║\n");
        printf("╚══════════════════════════════════════╝\n");
        printf("  Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayAllRecords(); break;
            case 2: searchRecord(); break;
            case 3: 
                printf("\n  👋 Logging out from User account...\n");
                return;
            default:
                printf("\n  ⚠️  Invalid choice! Please try again.\n");
        }
    }
}

// Guest Menu - Can only view records
void guestMenu() {
    int choice;

    while (1) {
        printf("\n╔══════════════════════════════════════╗\n");
        printf("║           GUEST MENU                 ║\n");
        printf("╠══════════════════════════════════════╣\n");
        printf("║  1. Display All Records              ║\n");
        printf("║  2. Logout                           ║\n");
        printf("╚══════════════════════════════════════╝\n");
        printf("  Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayAllRecords(); break;
            case 2: 
                printf("\n  👋 Logging out from Guest account...\n");
                return;
            default:
                printf("\n  ⚠️  Invalid choice! Please try again.\n");
        }
    }
}

// Main function
int main() {
    int mainChoice;
    char role[20];

    while (1) {
        printHeader();
        
        printf("\n╔══════════════════════════════════════╗\n");
        printf("║           MAIN MENU                  ║\n");
        printf("╠══════════════════════════════════════╣\n");
        printf("║  1. Login                            ║\n");
        printf("║  2. Exit                             ║\n");
        printf("╚══════════════════════════════════════╝\n");
        printf("  Enter your choice: ");
        scanf("%d", &mainChoice);

        switch (mainChoice) {
            case 1:
                if (login(role)) {
                    if (strcmp(role, "admin") == 0) {
                        adminMenu();
                    } else if (strcmp(role, "staff") == 0) {
                        staffMenu();
                    } else if (strcmp(role, "user") == 0) {
                        userMenu();
                    } else if (strcmp(role, "guest") == 0) {
                        guestMenu();
                    }
                }
                break;
            case 2:
                printf("\n  ════════════════════════════════════════\n");
                printf("    Thank you for using the system! 👋\n");
                printf("  ════════════════════════════════════════\n\n");
                exit(0);
            default:
                printf("\n  ⚠️  Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
