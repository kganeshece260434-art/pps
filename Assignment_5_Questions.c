/* Programming for Problem Solving - Assignment (Questions 1 to 5)
   Combined menu-driven C program.
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* QUESTION 1: Find smallest unreserved prime slot */
int isPrime(int n) {
    if (n < 2) return 0;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return 0;
    return 1;
}
void question1(void) {
    int lo, hi, found = 0;
    printf("Enter lower and upper limits (1 <= lo <= hi <= 10000): ");
    if (scanf("%d %d", &lo, &hi) != 2) return;
    if (lo < 1 || hi > 10000 || lo > hi) { printf("Invalid range.\n"); return; }
    for (int i = lo; i <= hi; i++) {
        if (i != 1 && isPrime(i)) { printf("Smallest unreserved prime slot: %d\n", i); found = 1; break; }
    }
    if (!found) printf("No admissible prime slot found.\n");
}

/* QUESTION 2: Fine calculator (assumption: student exemption applies) */
float calculateFine(int days, int student, int holiday) {
    float fine = 0;
    if (days < 0) return -1;
    if (student || holiday) return 0;
    for (int d = 1; d <= days; d++) fine += (d <= 3) ? 2 : 5;
    return fine > 100 ? 100 : fine;
}
void question2(void) {
    int days, student, holiday;
    printf("Enter overdue days: "); if (scanf("%d", &days) != 1) return;
    printf("Student exemption? (1=yes, 0=no): "); if (scanf("%d", &student) != 1) return;
    printf("Exempt holiday? (1=yes, 0=no): "); if (scanf("%d", &holiday) != 1) return;
    float fine = calculateFine(days, student, holiday);
    if (fine < 0) printf("Invalid overdue days.\n"); else printf("Fine = %.2f\n", fine);
}

/* QUESTION 3: Parallel arrays, find all duplicate IDs, sort by due date */
void question3(void) {
    int id[40], borrower[40], due[40], n, key, found = 0;
    printf("Number of loans (1-40): "); if (scanf("%d", &n) != 1) return;
    if (n < 1 || n > 40) { printf("Invalid count.\n"); return; }
    for (int i = 0; i < n; i++) {
        printf("Enter book ID, borrower number, due-date number: ");
        if (scanf("%d %d %d", &id[i], &borrower[i], &due[i]) != 3) return;
    }
    printf("Book ID to search: "); if (scanf("%d", &key) != 1) return;
    printf("Matching historical loans:\n");
    for (int i = 0; i < n; i++) if (id[i] == key) {
        printf("Book ID %d | Borrower %d | Due %d\n", id[i], borrower[i], due[i]); found = 1;
    }
    if (!found) printf("No matching book ID.\n");
    /* Stable bubble sort by due date; move all parallel data together */
    for (int i = 0; i < n - 1; i++) for (int j = 0; j < n - i - 1; j++) if (due[j] > due[j + 1]) {
        int t = due[j]; due[j] = due[j + 1]; due[j + 1] = t;
        t = id[j]; id[j] = id[j + 1]; id[j + 1] = t;
        t = borrower[j]; borrower[j] = borrower[j + 1]; borrower[j + 1] = t;
    }
    printf("Loans sorted by due date:\n");
    for (int i = 0; i < n; i++) printf("Book %d | Borrower %d | Due %d\n", id[i], borrower[i], due[i]);
}

/* QUESTION 4: Safe line input in 32-byte buffers */
int readLine(char s[], size_t size) {
    if (!fgets(s, (int)size, stdin)) return 0;
    size_t len = strlen(s);
    if (len && s[len - 1] == '\n') { s[len - 1] = '\0'; return 1; }
    int ch = getchar();
    if (ch == '\n' || ch == EOF) return 1; /* exact-fit line */
    while (ch != '\n' && ch != EOF) ch = getchar(); /* discard overflow */
    return -1;
}
void question4(void) {
    char title[32], citation[32]; int r;
    /* Consume newline left by menu scanf */
    int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}
    printf("Enter title (max 31 characters): "); r = readLine(title, sizeof title);
    if (r == 0) { printf("Input error.\n"); return; }
    if (r < 0) { printf("Title too long.\n"); return; }
    printf("Enter citation/text (max 31 characters): "); r = readLine(citation, sizeof citation);
    if (r == 0) { printf("Input error.\n"); return; }
    if (r < 0) { printf("Citation too long.\n"); return; }
    if (strcmp(title, citation) == 0) printf("Exact match.\n");
    else if (strstr(title, citation) != NULL) printf("Substring match.\n");
    else printf("No match.\n");
}

/* QUESTION 5: Validate outputs, reject aliasing and invalid days */
#define SUCCESS 0
#define ERR_NEGATIVE_DAYS 1
#define ERR_NULL_POINTER 2
#define ERR_ALIAS 3
int loanCheck(int days, int *amount, int *dueState) {
    if (amount == NULL || dueState == NULL) return ERR_NULL_POINTER;
    if (amount == dueState) return ERR_ALIAS;
    if (days < 0) return ERR_NEGATIVE_DAYS;
    /* Set outputs only after all validation; zero payable amount on valid non-overdue */
    *amount = 0; *dueState = (days > 0) ? 1 : 0;
    if (days > 0) {
        for (int d = 1; d <= days; d++) *amount += (d <= 3) ? 2 : 5;
        if (*amount > 100) *amount = 100;
    }
    return SUCCESS;
}
void question5(void) {
    int days, amount, dueState;
    printf("Enter overdue days: "); if (scanf("%d", &days) != 1) return;
    int status = loanCheck(days, &amount, &dueState);
    if (status == SUCCESS) {
        printf("Fine amount: %d\nDue state: %d\nError code: %d\n", amount, dueState, status);
    } else {
        printf("Error code: %d\nLoan check failed; no payable amount produced.\n", status);
    }
}

int main(void) {
    int choice;
    do {
        printf("\n--- Assignment Programs ---\n");
        printf("1. Prime shelf slot\n2. Fine calculator\n3. Search and sort loans\n4. Safe title/citation input\n5. Loan check with output pointers\n0. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) return 0;
        switch (choice) {
            case 1: question1(); break;
            case 2: question2(); break;
            case 3: question3(); break;
            case 4: question4(); break;
            case 5: question5(); break;
            case 0: printf("Exiting.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
