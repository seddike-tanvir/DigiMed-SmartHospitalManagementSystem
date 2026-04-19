#include<stdio.h>
#include<stdlib.h>
#include<string.h>

// -------- STRUCT --------
struct Patient {
    int id;
    char name[50];
    int age;
    char disease[100];
    char admitDate[20];
    int bedNo;
    struct Patient *next;
};

struct Report {
    int id;
    char test[50];
    char result[100];
    struct Report *next;
};

struct Patient *head = NULL;
struct Report *rhead = NULL;

// -------- GLOBAL --------
int beds[50];

// -------- FILE BASED LOGIN --------
void login(){
    char user[20], pass[20];
    char fuser[20], fpass[20];

    FILE *fp = fopen("admin.txt","r");

    if(fp == NULL){
        printf("Admin file not found!\n");
        exit(0);
    }

    printf("Username: ");
    scanf("%s",user);

    printf("Password: ");
    scanf("%s",pass);

    fscanf(fp,"%s %s",fuser,fpass);

    if(strcmp(user,fuser)==0 && strcmp(pass,fpass)==0){
        printf("Login Success!\n");
    } else {
        printf("Wrong Login!\n");
        exit(0);
    }

    fclose(fp);
}

// -------- BED --------
void initBeds(){
    for(int i=0;i<50;i++) beds[i]=0;
}

void showBeds(){
    printf("\n--- Bed Status ---\n");
    for(int i=0;i<10;i++){
        if(beds[i]==0) printf("Bed %d: Empty\n",i);
        else printf("Bed %d: Occupied\n",i);
    }
}

// -------- PATIENT --------
void addPatient(){
    struct Patient *newNode = (struct Patient*)malloc(sizeof(struct Patient));

    printf("ID: "); scanf("%d",&newNode->id);
    printf("Name: "); scanf(" %[^\n]",newNode->name);
    printf("Age: "); scanf("%d",&newNode->age);
    printf("Disease: "); scanf(" %[^\n]",newNode->disease);
    printf("Admit Date: "); scanf("%s",newNode->admitDate);
    printf("Bed No: "); scanf("%d",&newNode->bedNo);

    if(beds[newNode->bedNo]==1){
        printf("Bed Occupied!\n");
        free(newNode);
        return;
    }

    beds[newNode->bedNo]=1;

    newNode->next=head;
    head=newNode;

    printf("Patient Added!\n");
}

void showPatients(){
    struct Patient *temp=head;

    if(temp==NULL){
        printf("No patient!\n");
        return;
    }

    while(temp!=NULL){
        printf("\nID:%d Name:%s Disease:%s Bed:%d\n",
        temp->id,temp->name,temp->disease,temp->bedNo);
        temp=temp->next;
    }
}

// -------- LAB TEST --------
void labTest(){
    int id;
    char test[50], result[100];

    printf("Patient ID: ");
    scanf("%d",&id);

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
    scanf("%d",&id);

    struct Report *temp=rhead;

    while(temp!=NULL){
        if(temp->id==id){
            printf("Test:%s Result:%s\n",temp->test,temp->result);
        }
        temp=temp->next;
    }
}

// -------- BILL --------
void billing(){
    int days,testCost;

    printf("Days: ");
    scanf("%d",&days);

    printf("Test Cost: ");
    scanf("%d",&testCost);

    int total = (days*500)+testCost;

    printf("Total Bill = %d\n",total);
}

// -------- MAIN --------
int main(){

    int ch;

    login();
    initBeds();

    while(1){
        printf("\n--- MENU ---\n");
        printf("1.Add Patient\n2.Show Patient\n3.Bed Status\n4.Lab Test\n5.Show Report\n6.Billing\n7.Exit\n");

        printf("Enter choice: ");
        scanf("%d",&ch);

        switch(ch){
            case 1: addPatient(); break;
            case 2: showPatients(); break;
            case 3: showBeds(); break;
            case 4: labTest(); break;
            case 5: showReport(); break;
            case 6: billing(); break;
            case 7: exit(0);
            default: printf("Wrong choice!\n");
        }
    }
}