#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[100];
    char batch[20];
    char membership[10];
    char regDate[20];
    char dob[20];
    char interest[20];
} Student;

Student *DB = NULL;
int total = 0;

void loadDB() {
    FILE *fp = fopen("members.dat","rb");
    if(!fp){ 
        printf("Database Not Found, Starting Fresh\n");
        return; 
    }

    fread(&total, sizeof(int), 1, fp);

    if(total <= 0){
        DB = NULL;
        fclose(fp);
        return;
    }

    DB = malloc(total * sizeof(Student));
    fread(DB, sizeof(Student), total, fp);

    fclose(fp);
}

void saveDB() {
    FILE *fp = fopen("members.dat","wb");
    if(!fp){ printf("File Save Error\n"); return; }
    
    fwrite(&total, sizeof(int), 1, fp);
    if(total > 0) fwrite(DB, sizeof(Student), total, fp);

    fclose(fp);
}

int exists(int id){
    for(int i=0;i<total;i++)
        if(DB[i].id == id) return 1;
    return 0;
}

void addStudent(){
    Student s;

    printf("Enter Student ID: ");
    scanf("%d",&s.id);
    getchar();

    if(exists(s.id)){ printf("ID Exists!\n"); return; }

    printf("Full Name: "); fgets(s.name,100,stdin);
    printf("Batch(CS/SE/AI/CT): "); fgets(s.batch,20,stdin);
    printf("Membership (IEEE/ACM): "); fgets(s.membership,10,stdin);
    printf("Registration Date: "); fgets(s.regDate,20,stdin);
    printf("DOB: "); fgets(s.dob,20,stdin);
    printf("Interest: "); fgets(s.interest,20,stdin);

    s.name[strcspn(s.name,"\n")]=0;
    s.batch[strcspn(s.batch,"\n")]=0;
    s.membership[strcspn(s.membership,"\n")]=0;
    s.regDate[strcspn(s.regDate,"\n")]=0;
    s.dob[strcspn(s.dob,"\n")]=0;
    s.interest[strcspn(s.interest,"\n")]=0;

    DB = realloc(DB,(total+1)*sizeof(Student));
    DB[total++] = s;

    saveDB();
    printf("Record Added!\n");
}

void updateStudent(){
    int id, found=-1;
    printf("Enter ID: "); 
    scanf("%d",&id);
    getchar();

    for(int i=0;i<total;i++)
        if(DB[i].id==id) found=i;

    if(found==-1){ printf("Not Found!\n"); return; }

    int opt;
    printf("\n1.Update Batch\n2.Update Membership\n3.Update Both\nChoice: ");
    scanf("%d",&opt);
    getchar();

    if(opt==1){
        printf("New Batch: ");
        fgets(DB[found].batch,20,stdin);
        DB[found].batch[strcspn(DB[found].batch,"\n")] = 0;
    }
    else if(opt==2){
        printf("New Membership: ");
        fgets(DB[found].membership,10,stdin);
        DB[found].membership[strcspn(DB[found].membership,"\n")] = 0;
    }
    else if(opt==3){
        printf("New Batch: ");
        fgets(DB[found].batch,20,stdin);
        printf("New Membership: ");
        fgets(DB[found].membership,10,stdin);

        DB[found].batch[strcspn(DB[found].batch,"\n")]=0;
        DB[found].membership[strcspn(DB[found].membership,"\n")]=0;
    }

    printf("New Interest: ");
    fgets(DB[found].interest,20,stdin);
    DB[found].interest[strcspn(DB[found].interest,"\n")] = 0;

    printf("New Registration Date: ");
    fgets(DB[found].regDate,20,stdin);
    DB[found].regDate[strcspn(DB[found].regDate,"\n")]=0;

    printf("New DOB: ");
    fgets(DB[found].dob,20,stdin);
    DB[found].dob[strcspn(DB[found].dob,"\n")]=0;

    saveDB();
    printf("Updated!\n");
}

void deleteStudent(){
    int id,pos=-1;
    printf("Enter ID to delete: "); 
    scanf("%d",&id);
    getchar();

    for(int i=0;i<total;i++)
        if(DB[i].id==id) pos=i;

    if(pos==-1){ printf("Not Found!\n"); return; }

    for(int j=pos;j<total-1;j++)
        DB[j]=DB[j+1];

    total--;
    if(total == 0){
        free(DB);
        DB = NULL;
    } else {
        DB = realloc(DB,total*sizeof(Student));
    }

    saveDB();
    printf("Deleted!\n");
}

void viewAll(){
    if(total==0){ printf("Empty DB\n"); return; }

    for(int i=0;i<total;i++){
        printf("\nID:%d\nName:%s\nBatch:%s\nMembership:%s\nRegDate:%s\nDOB:%s\nInterest:%s\n",
        DB[i].id,DB[i].name,DB[i].batch,DB[i].membership,DB[i].regDate,DB[i].dob,DB[i].interest);
    }
}

void batchWise(){
    if(total==0){ printf("Empty DB\n"); return; }
    char b[20];

    getchar();
    printf("Enter Batch to Filter (CS/SE/AI/Cyber Security): ");
    fgets(b,20,stdin);
    b[strcspn(b,"\n")]=0;

    for(int i=0;i<total;i++)
        if(strcmp(DB[i].batch,b)==0){
            printf("\nID:%d | %s | %s | Interest:%s\n",
            DB[i].id,DB[i].name,DB[i].membership,DB[i].interest);
        }
}

int main(){
    loadDB();
    int choice;

    while(1){
        printf("\n1.Add\n2.Update\n3.Delete\n4.View All\n5.Batch Report\n6.Exit\nChoice: ");
        scanf("%d",&choice);

        switch(choice){
            case 1:addStudent();break;
            case 2:updateStudent();break;
            case 3:deleteStudent();break;
            case 4:viewAll();break;
            case 5:batchWise();break;
            case 6:saveDB();free(DB);return 0;
            default:printf("Invalid\n");
        }
    }
}
