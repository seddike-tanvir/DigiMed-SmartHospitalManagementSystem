#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATIENTS 100
#define MAX_BEDS 50

// ===================== DATA STRUCTURES =====================

struct Medicine {
    char name[50];
    struct Medicine *next;
};

struct Patient {
    int id, age, bedNo;
    char name[50], disease[100], admitDate[20], doctor[50];
    struct Medicine *history;
    struct Patient *left, *right;
};

struct Report {
    int id;
    char test[50], result[100];
    struct Report *next;
};

struct QueueNode {
    struct Patient *patient;
    struct QueueNode *next;
};

// ===================== GLOBAL VARIABLES =====================

struct Patient *root = NULL;
struct Report *rhead = NULL;
struct QueueNode *front = NULL, *rear = NULL;

int beds[MAX_BEDS] = {0};
int nextPatientID = 1;

// ===================== LOGIN =====================

void login(void) {
    char user[20], pass[20], fuser[20], fpass[20];
    int found = 0;

    FILE *fp = fopen("admin.txt", "r");

    if (fp == NULL) {
        printf("Admin file not found!\n");
        exit(1);
    }

    printf("\n============================================\n");
    printf("   DigiMed - Smart Hospital Management\n");
    printf("============================================\n");

    printf("Username: ");
    scanf("%19s", user);

    printf("Password: ");
    scanf("%19s", pass);

    while (fscanf(fp, "%19s %19s", fuser, fpass) == 2) {
        if (strcmp(user, fuser) == 0 &&
            strcmp(pass, fpass) == 0) {
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found) {
        printf("Wrong login! Access Denied.\n");
        exit(1);
    }

    printf("\nLogin Successful! Welcome, %s\n", user);
}

// ===================== BASIC UTILITIES =====================

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void initBeds(void) {
    for (int i = 0; i < MAX_BEDS; i++)
        beds[i] = 0;
}

void showBeds(void) {
    printf("\n--- Bed Status ---\n");

    for (int i = 1; i < MAX_BEDS; i++) {
        printf("Bed %d: %s\n", i,
               beds[i] ? "Occupied" : "Empty");
    }
}

// ===================== BST: PATIENT MANAGEMENT =====================

struct Patient *createPatient(void) {

    struct Patient *p = malloc(sizeof(struct Patient));
    int bed;

    if (p == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    p->id = nextPatientID++;

    printf("\nAssigned Patient ID: %04d\n", p->id);

    printf("Enter Name: ");
    scanf(" %49[^\n]", p->name);

    printf("Enter Age: ");

    if (scanf("%d", &p->age) != 1 || p->age <= 0) {
        printf("Invalid age!\n");
        clearInput();
        free(p);
        return NULL;
    }

    printf("Enter Disease: ");
    scanf(" %99[^\n]", p->disease);

    printf("Enter Admit Date: ");
    scanf(" %19[^\n]", p->admitDate);

    printf("Enter Bed Number (1-49): ");

    if (scanf("%d", &bed) != 1 ||
        bed < 1 || bed >= MAX_BEDS) {

        printf("Invalid bed number!\n");
        clearInput();
        free(p);
        return NULL;
    }

    if (beds[bed]) {
        printf("Bed is already occupied!\n");
        free(p);
        return NULL;
    }

    p->bedNo = bed;
    beds[bed] = 1;

    printf("Enter Doctor Name: ");
    scanf(" %49[^\n]", p->doctor);

    p->history = NULL;
    p->left = NULL;
    p->right = NULL;

    return p;
}

// BST Insertion - O(log n) average, O(n) worst

struct Patient *insertPatient(struct Patient *tree,
                              struct Patient *p) {

    if (tree == NULL)
        return p;

    if (p->id < tree->id)
        tree->left = insertPatient(tree->left, p);

    else if (p->id > tree->id)
        tree->right = insertPatient(tree->right, p);

    return tree;
}

// BST Searching

struct Patient *searchByID(struct Patient *tree, int id) {

    if (tree == NULL || tree->id == id)
        return tree;

    if (id < tree->id)
        return searchByID(tree->left, id);

    return searchByID(tree->right, id);
}

// Display Patient

void displayPatient(struct Patient *p) {

    if (p == NULL)
        return;

    printf("\nID: %04d | Name: %s | Age: %d\n",
           p->id, p->name, p->age);

    printf("Disease: %s | Admit Date: %s\n",
           p->disease, p->admitDate);

    printf("Bed: %d | Doctor: %s\n",
           p->bedNo, p->doctor);

    struct Medicine *m = p->history;

    if (m) {
        printf("Medicine History: ");

        while (m) {
            printf("%s ", m->name);
            m = m->next;
        }

        printf("\n");
    }
}

// Inorder Traversal

void displayAll(struct Patient *tree) {

    if (tree == NULL)
        return;

    displayAll(tree->left);
    displayPatient(tree);
    displayAll(tree->right);
}

// Store BST records in array

void storePatients(struct Patient *tree,
                   struct Patient *arr[], int *n) {

    if (tree == NULL || *n >= MAX_PATIENTS)
        return;

    storePatients(tree->left, arr, n);

    arr[(*n)++] = tree;

    storePatients(tree->right, arr, n);
}

// ===================== SEARCHING ALGORITHMS =====================

// Linear Search - O(n)

struct Patient *linearSearch(struct Patient *arr[],
                             int n, int id) {

    for (int i = 0; i < n; i++) {

        if (arr[i]->id == id)
            return arr[i];
    }

    return NULL;
}

// Iterative Binary Search - O(log n)
// Array must be sorted by Patient ID.

struct Patient *binarySearch(struct Patient *arr[],
                             int n, int id) {

    int low = 0;
    int high = n - 1;

    while (low <= high) {

        int mid = low + (high - low) / 2;

        if (arr[mid]->id == id)
            return arr[mid];

        if (arr[mid]->id < id)
            low = mid + 1;

        else
            high = mid - 1;
    }

    return NULL;
}

// Recursive Binary Search - O(log n)

struct Patient *recursiveBinarySearch(
    struct Patient *arr[], int low, int high, int id) {

    if (low > high)
        return NULL;

    int mid = low + (high - low) / 2;

    if (arr[mid]->id == id)
        return arr[mid];

    if (id < arr[mid]->id)
        return recursiveBinarySearch(
            arr, low, mid - 1, id);

    return recursiveBinarySearch(
        arr, mid + 1, high, id);
}

// ===================== SORTING ALGORITHMS =====================

// Compare Patients
// field 1 = ID, field 2 = Name

int comparePatients(struct Patient *a,
                    struct Patient *b, int field) {

    if (field == 1)
        return (a->id > b->id) - (a->id < b->id);

    return strcmp(a->name, b->name);
}

// Swap Patients

void swapPatients(struct Patient **a,
                  struct Patient **b) {

    struct Patient *temp = *a;
    *a = *b;
    *b = temp;
}

// Bubble Sort - O(n^2)

void bubbleSort(struct Patient *arr[],
                int n, int field) {

    for (int i = 0; i < n - 1; i++) {

        int swapped = 0;

        for (int j = 0; j < n - i - 1; j++) {

            if (comparePatients(arr[j],
                                arr[j + 1], field) > 0) {

                swapPatients(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }

        if (!swapped)
            break;
    }
}

// Selection Sort - O(n^2)

void selectionSort(struct Patient *arr[],
                   int n, int field) {

    for (int i = 0; i < n - 1; i++) {

        int minIndex = i;

        for (int j = i + 1; j < n; j++) {

            if (comparePatients(arr[j],
                                arr[minIndex], field) < 0) {

                minIndex = j;
            }
        }

        if (minIndex != i)
            swapPatients(&arr[i], &arr[minIndex]);
    }
}

// Insertion Sort - O(n^2)

void insertionSort(struct Patient *arr[],
                   int n, int field) {

    for (int i = 1; i < n; i++) {

        struct Patient *key = arr[i];
        int j = i - 1;

        while (j >= 0 &&
               comparePatients(arr[j], key, field) > 0) {

            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

// Merge Sort - O(n log n)

void merge(struct Patient *arr[],
           struct Patient *temp[],
           int left, int mid, int right, int field) {

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {

        if (comparePatients(arr[i], arr[j], field) <= 0)
            temp[k++] = arr[i++];

        else
            temp[k++] = arr[j++];
    }

    while (i <= mid)
        temp[k++] = arr[i++];

    while (j <= right)
        temp[k++] = arr[j++];

    for (i = left; i <= right; i++)
        arr[i] = temp[i];
}

void mergeSortHelper(struct Patient *arr[],
                     struct Patient *temp[],
                     int left, int right, int field) {

    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSortHelper(arr, temp, left, mid, field);

    mergeSortHelper(arr, temp, mid + 1, right, field);

    merge(arr, temp, left, mid, right, field);
}

void mergeSort(struct Patient *arr[], int n, int field) {

    struct Patient *temp[MAX_PATIENTS];

    if (n > 1)
        mergeSortHelper(arr, temp, 0, n - 1, field);
}

// Quick Sort - Average O(n log n), Worst O(n^2)

int partition(struct Patient *arr[],
              int low, int high, int field) {

    struct Patient *pivot = arr[high];

    int i = low - 1;

    for (int j = low; j < high; j++) {

        if (comparePatients(arr[j], pivot, field) <= 0) {

            i++;
            swapPatients(&arr[i], &arr[j]);
        }
    }

    swapPatients(&arr[i + 1], &arr[high]);

    return i + 1;
}

void quickSort(struct Patient *arr[],
               int low, int high, int field) {

    if (low < high) {

        int pi = partition(arr, low, high, field);

        quickSort(arr, low, pi - 1, field);

        quickSort(arr, pi + 1, high, field);
    }
}

// ===================== ALGORITHM ANALYSIS =====================

void showAlgorithmAnalysis(void) {

    printf("\n========== ALGORITHM COMPLEXITY ==========\n");

    printf("\nSEARCHING ALGORITHMS\n");

    printf("Linear Search: Best O(1), Average/Worst O(n)\n");

    printf("Binary Search: Best O(1), Average/Worst O(log n)\n");

    printf("Recursive Binary Search: Best O(1), Average/Worst O(log n)\n");

    printf("\nSORTING ALGORITHMS\n");

    printf("Bubble Sort: Best O(n), Average/Worst O(n^2)\n");

    printf("Selection Sort: Best/Average/Worst O(n^2)\n");

    printf("Insertion Sort: Best O(n), Average/Worst O(n^2)\n");

    printf("Merge Sort: Best/Average/Worst O(n log n)\n");

    printf("Quick Sort: Best/Average O(n log n), Worst O(n^2)\n");

    printf("\nAUXILIARY SPACE COMPLEXITY\n");

    printf("Bubble Sort: O(1)\n");
    printf("Selection Sort: O(1)\n");
    printf("Insertion Sort: O(1)\n");
    printf("Merge Sort: O(n)\n");
    printf("Quick Sort: O(log n) average stack\n");

    printf("\nNote: Binary Search requires sorted ID data.\n");
}

// ===================== QUEUE =====================

void enqueue(struct Patient *p) {

    struct QueueNode *node = malloc(sizeof(struct QueueNode));

    if (!node) {
        printf("Memory allocation failed!\n");
        return;
    }

    node->patient = p;
    node->next = NULL;

    if (rear == NULL)
        front = rear = node;

    else {
        rear->next = node;
        rear = node;
    }

    printf("Patient added to queue.\n");
}

void dequeue(void) {

    if (front == NULL) {
        printf("Queue is empty!\n");
        return;
    }

    struct QueueNode *temp = front;

    printf("Serving Patient: %s\n",
           temp->patient->name);

    front = front->next;

    if (front == NULL)
        rear = NULL;

    free(temp);
}

void displayQueue(void) {

    struct QueueNode *temp = front;

    if (!temp) {
        printf("Queue is empty!\n");
        return;
    }

    printf("\nWaiting Queue: ");

    while (temp) {
        printf("%s -> ", temp->patient->name);
        temp = temp->next;
    }

    printf("NULL\n");
}

// ===================== LAB REPORTS =====================

void labTest(void) {

    int id;
    char test[50], result[100];

    printf("Patient ID: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        clearInput();
        return;
    }

    if (searchByID(root, id) == NULL) {
        printf("Patient not found!\n");
        return;
    }

    printf("Test Name: ");
    scanf(" %49[^\n]", test);

    printf("Result: ");
    scanf(" %99[^\n]", result);

    struct Report *r = malloc(sizeof(struct Report));

    if (!r) {
        printf("Memory allocation failed!\n");
        return;
    }

    r->id = id;
    strcpy(r->test, test);
    strcpy(r->result, result);

    r->next = rhead;
    rhead = r;

    FILE *fp = fopen("report.txt", "a");

    if (fp) {
        fprintf(fp, "%d|%s|%s\n", id, test, result);
        fclose(fp);
    }

    printf("Report saved successfully!\n");
}

void showReport(void) {

    int id, found = 0;

    printf("Enter Patient ID: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        clearInput();
        return;
    }

    struct Report *temp = rhead;

    while (temp) {

        if (temp->id == id) {

            printf("Test: %s | Result: %s\n",
                   temp->test, temp->result);

            found = 1;
        }

        temp = temp->next;
    }

    if (!found)
        printf("No report found in current session.\n");
}

// ===================== BILLING =====================

void billing(void) {

    int days, testCost;

    printf("Admission Days: ");

    if (scanf("%d", &days) != 1 || days < 0) {
        printf("Invalid days!\n");
        clearInput();
        return;
    }

    printf("Test Cost: ");

    if (scanf("%d", &testCost) != 1 || testCost < 0) {
        printf("Invalid cost!\n");
        clearInput();
        return;
    }

    printf("Total Bill = %d\n", days * 500 + testCost);
}

// ===================== MEDICINE =====================

void addMedicine(int id) {

    struct Patient *p = searchByID(root, id);

    if (!p) {
        printf("Patient not found!\n");
        return;
    }

    struct Medicine *m = malloc(sizeof(struct Medicine));

    if (!m) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter Medicine Name: ");
    scanf(" %49[^\n]", m->name);

    m->next = p->history;
    p->history = m;

    printf("Medicine added successfully!\n");
}

// ===================== SEARCHING MENU =====================

void searchingMenu(void) {

    struct Patient *arr[MAX_PATIENTS];
    struct Patient *result = NULL;

    int n = 0, id, choice;

    storePatients(root, arr, &n);

    if (n == 0) {
        printf("No patient records available!\n");
        return;
    }

    printf("\n1. Linear Search\n");
    printf("2. Iterative Binary Search\n");
    printf("3. Recursive Binary Search\n");

    printf("Enter Choice: ");

    if (scanf("%d", &choice) != 1) {
        clearInput();
        printf("Invalid choice!\n");
        return;
    }

    printf("Enter Patient ID: ");

    if (scanf("%d", &id) != 1) {
        clearInput();
        printf("Invalid ID!\n");
        return;
    }

    if (choice == 1)
        result = linearSearch(arr, n, id);

    else if (choice == 2)
        result = binarySearch(arr, n, id);

    else if (choice == 3)
        result = recursiveBinarySearch(arr, 0, n - 1, id);

    else {
        printf("Wrong choice!\n");
        return;
    }

    if (result)
        displayPatient(result);

    else
        printf("Patient not found!\n");
}

// ===================== SORTING MENU =====================

void sortingMenu(void) {

    struct Patient *arr[MAX_PATIENTS];

    int n = 0, field, algorithm;

    storePatients(root, arr, &n);

    if (n == 0) {
        printf("No patient records available!\n");
        return;
    }

    printf("\nSort By:\n");
    printf("1. Patient ID\n");
    printf("2. Patient Name\n");

    printf("Enter Choice: ");

    if (scanf("%d", &field) != 1 ||
        (field != 1 && field != 2)) {

        clearInput();
        printf("Invalid choice!\n");
        return;
    }

    printf("\nSorting Algorithms:\n");

    printf("1. Bubble Sort\n");
    printf("2. Selection Sort\n");
    printf("3. Insertion Sort\n");
    printf("4. Merge Sort\n");
    printf("5. Quick Sort\n");

    printf("Enter Choice: ");

    if (scanf("%d", &algorithm) != 1) {
        clearInput();
        printf("Invalid choice!\n");
        return;
    }

    switch (algorithm) {

        case 1:
            bubbleSort(arr, n, field);
            break;

        case 2:
            selectionSort(arr, n, field);
            break;

        case 3:
            insertionSort(arr, n, field);
            break;

        case 4:
            mergeSort(arr, n, field);
            break;

        case 5:
            quickSort(arr, 0, n - 1, field);
            break;

        default:
            printf("Wrong choice!\n");
            return;
    }

    printf("\nSorted Patient Records:\n");

    for (int i = 0; i < n; i++)
        displayPatient(arr[i]);
}

// ===================== QUEUE MENU =====================

void queueMenu(void) {

    int choice, id;

    printf("\n1. Enqueue Patient\n");
    printf("2. Dequeue Patient\n");
    printf("3. Display Queue\n");

    printf("Enter Choice: ");

    if (scanf("%d", &choice) != 1) {
        clearInput();
        printf("Invalid choice!\n");
        return;
    }

    if (choice == 1) {

        printf("Enter Patient ID: ");

        if (scanf("%d", &id) != 1) {
            clearInput();
            printf("Invalid ID!\n");
            return;
        }

        struct Patient *p = searchByID(root, id);

        if (p)
            enqueue(p);

        else
            printf("Patient not found!\n");
    }

    else if (choice == 2)
        dequeue();

    else if (choice == 3)
        displayQueue();

    else
        printf("Wrong choice!\n");
}

// ===================== MEMORY CLEANUP =====================

void freePatients(struct Patient *tree) {

    if (!tree)
        return;

    freePatients(tree->left);
    freePatients(tree->right);

    struct Medicine *m = tree->history;

    while (m) {
        struct Medicine *next = m->next;
        free(m);
        m = next;
    }

    free(tree);
}

void cleanup(void) {

    freePatients(root);

    while (rhead) {
        struct Report *next = rhead->next;
        free(rhead);
        rhead = next;
    }

    while (front) {
        struct QueueNode *next = front->next;
        free(front);
        front = next;
    }
}

// ===================== MAIN PROGRAM =====================

int main(void) {

    login();
    initBeds();

    int choice;

    while (1) {

        printf("\n=================================================\n");
        printf("             DigiMed - MAIN MENU\n");
        printf("=================================================\n");

        printf("1. Add Patient\n");
        printf("2. Search Patient (BST)\n");
        printf("3. Show All Patients (Inorder)\n");
        printf("4. Bed Status\n");
        printf("5. Lab Test\n");
        printf("6. Show Lab Report\n");
        printf("7. Billing\n");
        printf("8. Queue Management\n");
        printf("9. Sorting Algorithms\n");
        printf("10. Add Medicine\n");
        printf("11. Searching Algorithms\n");
        printf("12. Algorithm Complexity Analysis\n");
        printf("13. Logout\n");

        printf("=================================================\n");

        printf("Enter Choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("Invalid input!\n");
            continue;
        }

        switch (choice) {

            case 1: {
                struct Patient *p = createPatient();

                if (p)
                    root = insertPatient(root, p);

                break;
            }

            case 2: {

                int id;

                printf("Enter Patient ID: ");

                if (scanf("%d", &id) != 1) {
                    clearInput();
                    printf("Invalid ID!\n");
                    break;
                }

                struct Patient *p = searchByID(root, id);

                if (p)
                    displayPatient(p);

                else
                    printf("Patient not found!\n");

                break;
            }

            case 3:
                displayAll(root);
                break;

            case 4:
                showBeds();
                break;

            case 5:
                labTest();
                break;

            case 6:
                showReport();
                break;

            case 7:
                billing();
                break;

            case 8:
                queueMenu();
                break;

            case 9:
                sortingMenu();
                break;

            case 10: {

                int id;

                printf("Enter Patient ID: ");

                if (scanf("%d", &id) != 1) {
                    clearInput();
                    printf("Invalid ID!\n");
                    break;
                }

                addMedicine(id);
                break;
            }

            case 11:
                searchingMenu();
                break;

            case 12:
                showAlgorithmAnalysis();
                break;

            case 13:

                cleanup();

                printf("Logged out successfully!\n");

                return 0;

            default:
                printf("Wrong choice!\n");
        }
    }

    return 0;
}
