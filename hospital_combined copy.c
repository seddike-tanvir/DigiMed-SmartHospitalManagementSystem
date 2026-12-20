#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// -------- STRUCTS --------
struct Medicine {
    char name[50];
    struct Medicine* next;
};

struct Patient {
    int id;
    char name[50];
    int age;
    char disease[100];
    char admitDate[20];
    int bedNo;
    char doctor[50];
    struct Medicine* history;
    struct Patient *left;
    struct Patient *right;
};

struct Report {
    int id;
    char test[50];
    char result[100];
    struct Report *next;
};

struct QueueNode {
    struct Patient* patient;
    struct QueueNode* next;
};

// -------- GLOBALS --------
struct Patient *root = NULL;
struct Report *rhead = NULL;
struct QueueNode *front = NULL, *rear = NULL;
int beds[50];
int nextPatientID = 1;

// -------- LOGIN --------
void login(){
    char user[20], pass[20];
    char fuser[20], fpass[20];
    int found = 0;

    FILE *fp = fopen("admin.txt","r");

    if(fp == NULL){
        printf("Admin file not found!\n");
        exit(0);
    }


    printf("\n =============================================================");
    printf("\n    Welcome to DigiMed - Smart Hospital Management System");
    printf("\n =============================================================\n");
    printf("\n Login to DigiMed\n");
    
    printf("    Username: ");
    scanf("%s",user);

    printf("    Password: ");
    scanf("%s",pass);

    while(fscanf(fp,"%s %s",fuser,fpass) == 2){
        if(strcmp(user,fuser)==0 && strcmp(pass,fpass)==0){
            found = 1;
            break;
        }
    }

    if(found){
        printf("\n");
        printf("\n =============================================================\n");
        printf("             DigiMed - Welcome %-40s \n", user);
        printf("                                                             \n");
        printf("                     Login Successful!                      ");
        printf("\n =============================================================\n");
        printf("\n");
    } else {
        printf("\n----- Wrong Login! Access Denied -----\n\n");
        exit(0);
    }

    fclose(fp);
}

// -------- BEDS --------
void initBeds(){
    for(int i=0;i<50;i++) {
        beds[i]=0;
    }
}

void showBeds(){
    printf("\n--- Bed Status ---\n");
    for(int i=0;i<10;i++){
        if(beds[i+1]==0) printf("Bed %d: Empty\n",i+1);
        else printf("Bed %d: Occupied\n",i+1);
    }
}

// -------- PATIENT (BST) --------
struct Patient* createPatient() {
    struct Patient* newP = (struct Patient*)malloc(sizeof(struct Patient));

    newP->id = nextPatientID++;
    printf("\nAssigned Patient ID: %04d\n", newP->id);

    printf("Enter Name: ");
    scanf(" %[^\n]", newP->name);

    printf("Enter Age: ");
    if(scanf("%d", &newP->age) != 1){
        printf("Invalid age input\n");
        while(getchar() != '\n'); // clear buffer
        free(newP);
        return NULL;
    }

    printf("Enter Disease: ");
    scanf(" %[^\n]", newP->disease);

    printf("Enter Admit Date: ");
    scanf(" %[^\n]", newP->admitDate);

    printf("Enter Bed No: ");
    int bed;
    if(scanf("%d", &bed) != 1 || bed < 0 || bed >= 50){
        printf("Invalid bed number\n");
        while(getchar() != '\n'); // clear buffer
        free(newP);
        return NULL;
    }
    if(beds[bed]==1){
        printf("Bed Occupied!\n");
        free(newP);
        return NULL;
    }
    newP->bedNo = bed;
    beds[bed]=1;

    printf("Enter Doctor Name: ");
    scanf(" %[^\n]", newP->doctor);

    newP->history = NULL;
    newP->left = newP->right = NULL;

    return newP;
}

struct Patient* insertPatient(struct Patient* root, struct Patient* newP) {
    if (root == NULL) return newP;

    if (newP->id < root->id)
        root->left = insertPatient(root->left, newP);
    else if (newP->id > root->id)
        root->right = insertPatient(root->right, newP);
    else
        printf("Duplicate ID not allowed!\n");

    return root;
}

struct Patient* searchByID(struct Patient* root, int id) {
    if (root == NULL || root->id == id) return root;

    if (id < root->id)
        return searchByID(root->left, id);
    else
        return searchByID(root->right, id);
}

void displayPatient(struct Patient* p) {
    if (p == NULL) return;

    printf("\nID: %04d\nName: %s\nAge: %d\nDisease: %s\nAdmit Date: %s\nBed: %d\nDoctor: %s\n",
            p->id, p->name, p->age, p->disease, p->admitDate, p->bedNo, p->doctor);

    struct Medicine* med = p->history;
    if(med){
        printf("Medicine History: ");
        while(med){
            printf("%s ", med->name);
            med = med->next;
        }
        printf("\n");
    }
}

void displayAll(struct Patient* root) {
    if (root == NULL) return;

    displayAll(root->left);
    displayPatient(root);
    displayAll(root->right);
}

// -------- QUEUE --------
void enqueue(struct Patient* p) {
    struct QueueNode* temp = (struct QueueNode*)malloc(sizeof(struct QueueNode));
    temp->patient = p;
    temp->next = NULL;

    if (rear == NULL) {
        front = rear = temp;
        return;
    }

    rear->next = temp;
    rear = temp;
}

void dequeue() {
    if (front == NULL) {
        printf("Queue Empty!\n");
        return;
    }

    printf("Serving Patient: %s\n", front->patient->name);

    struct QueueNode* temp = front;
    front = front->next;
    free(temp);
}

void displayQueue() {
    struct QueueNode* temp = front;
    while (temp != NULL) {
        printf("%s -> ", temp->patient->name);
        temp = temp->next;
    }
    printf("NULL\n");
}

// -------- SORTING --------
void storePatients(struct Patient* root, struct Patient* arr[], int* i) {
    if (root == NULL) return;

    storePatients(root->left, arr, i);
    arr[(*i)++] = root;
    storePatients(root->right, arr, i);
}

void sortByName(struct Patient* arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (strcmp(arr[j]->name, arr[j+1]->name) > 0) {
                struct Patient* temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void sortByID(struct Patient* arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int min = i;
        for (int j = i+1; j < n; j++) {
            if (arr[j]->id < arr[min]->id)
                min = j;
        }
        struct Patient* temp = arr[i];
        arr[i] = arr[min];
        arr[min] = temp;
    }
}

// -------- LAB TEST --------
void labTest(){
    int id;
    char test[50], result[100];

    printf("Patient ID: ");
    if(scanf("%d",&id) != 1){
        printf("Invalid ID\n");
        while(getchar() != '\n');
        return;
    }

    printf("Test Name: ");
    scanf(" %[^\n]",test);

    printf("Result: ");
    scanf(" %[^\n]",result);

    struct Report *newR = (struct Report*)malloc(sizeof(struct Report));

    newR->id=id;
    strcpy(newR->test,test);
    strcpy(newR->result,result);

    newR->next=rhead;
    rhead=newR;

    FILE *fp=fopen("report.txt","a");
    fprintf(fp,"%d %s %s\n",id,test,result);
    fclose(fp);

    printf("Report Saved!\n");
}

// -------- SHOW REPORT --------
void showReport(){
    int id;
    printf("Enter ID: ");
    if(scanf("%d",&id) != 1){
        printf("Invalid ID\n");
        while(getchar() != '\n');
        return;
    }

    struct Report *temp=rhead;

    while(temp!=NULL){
        if(temp->id==id){
            printf("Test:%s Result:%s\n",temp->test,temp->result);
        }
        temp=temp->next;
    }
}

// -------- BILLING --------
void billing(){
    int days,testCost;

    printf("Days: ");
    if(scanf("%d",&days) != 1){
        printf("Invalid days\n");
        while(getchar() != '\n');
        return;
    }

    printf("Test Cost: ");
    if(scanf("%d",&testCost) != 1){
        printf("Invalid test cost\n");
        while(getchar() != '\n');
        return;
    }

    int total = (days*500)+testCost;

    printf("Total Bill = %d\n",total);
}

// -------- ADD MEDICINE --------
void addMedicine(int id){
    struct Patient* p = searchByID(root, id);
    if(!p){
        printf("Patient not found\n");
        return;
    }

    struct Medicine* newM = (struct Medicine*)malloc(sizeof(struct Medicine));
    printf("Enter Medicine Name: ");
    scanf(" %[^\n]", newM->name);

    newM->next = p->history;
    p->history = newM;

    printf("Medicine added\n");
}

// -------- ADD ADMIN --------
void addAdmin(){
    char user[20], pass[20];

    printf("Enter New Admin Username: ");
    scanf(" %[^\n]", user);

    printf("Enter New Admin Password: ");
    scanf(" %[^\n]", pass);

    FILE *fp = fopen("admin.txt", "r+");
    if(fp == NULL){
        printf("Error opening admin file!\n");
        return;
    }

    // Seek to end to check if we need to add a newline
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    if(size > 0){
        fseek(fp, -1, SEEK_END);
        char last = fgetc(fp);
        if(last != '\n'){
            fseek(fp, 0, SEEK_END);
            fprintf(fp, "\n");
        }
    }

    fprintf(fp, "%s %s\n", user, pass);
    fclose(fp);

    printf("New Admin Added Successfully!\n");
}

// -------- MAIN --------
int main(){
    login();
    initBeds();

    int ch;

    while(1){
        printf("\n=============================================================");
        printf("\nDigiMed - Select MENU\n");
        printf("1.Add Patient\n2.Search Patient\n3.Show All Patients\n4.Bed Status\n5.Lab Test\n6.Show Report\n7.Billing\n8.Queue System\n9.Sort Patients\n10.Add Medicine\n11.Add Admin\n12.Logout");
        printf("\n=============================================================\n");


        printf("\nEnter choice: ");
        if(scanf("%d",&ch) != 1){
            printf("Invalid choice\n");
            while(getchar() != '\n');
            continue;
        }

        switch(ch){
            case 1: {
                struct Patient* p = createPatient();
                if(p) root = insertPatient(root, p);
                break;
            }
            case 2: {
                int id;
                printf("Enter ID: ");
                if(scanf("%d",&id) != 1){
                    printf("Invalid ID\n");
                    while(getchar() != '\n');
                    break;
                }
                struct Patient* p = searchByID(root, id);
                if(p) displayPatient(p);
                else printf("Not found\n");
                break;
            }
            case 3: displayAll(root); break;
            case 4: showBeds(); break;
            case 5: labTest(); break;
            case 6: showReport(); break;
            case 7: billing(); break;
            case 8: {
                int qch;
                printf("1.Enqueue 2.Dequeue 3.Display\n");
                if(scanf("%d",&qch) != 1){
                    printf("Invalid choice\n");
                    while(getchar() != '\n');
                    break;
                }
                if(qch==1){
                    int id;
                    printf("Enter ID: ");
                    if(scanf("%d",&id) != 1){
                        printf("Invalid ID\n");
                        while(getchar() != '\n');
                        break;
                    }
                    struct Patient* p = searchByID(root, id);
                    if(p) enqueue(p);
                    else printf("Not found\n");
                } else if(qch==2) dequeue();
                else if(qch==3) displayQueue();
                else printf("Wrong choice\n");
                break;
            }
            case 9: {
                struct Patient* arr[100];
                int n=0;
                storePatients(root, arr, &n);
                int s;
                printf("1.Sort by Name 2.Sort by ID\n");
                if(scanf("%d",&s) != 1){
                    printf("Invalid choice\n");
                    while(getchar() != '\n');
                    break;
                }
                if(s==1) sortByName(arr,n);
                else if(s==2) sortByID(arr,n);
                else {
                    printf("Wrong choice\n");
                    break;
                }
                for(int i=0;i<n;i++) displayPatient(arr[i]);
                break;
            }
            case 10: {
                int id;
                printf("Enter Patient ID: ");
                if(scanf("%d",&id) != 1){
                    printf("Invalid ID\n");
                    while(getchar() != '\n');
                    break;
                }
                addMedicine(id);
                break;
            }
            case 11: addAdmin(); break;
            case 12: exit(0);
            default: printf("Wrong choice\n");
        }
    }

    return 0;
}