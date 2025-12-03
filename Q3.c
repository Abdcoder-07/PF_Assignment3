#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[100];
    char designation[100];
    float salary;
} Employee;

void showEmployees(Employee emp[], int n){
    int i;
    printf("\n%-10s %-25s %-18s %-10s\n","ID","Name","Designation","Salary");
    for(i=0;i<n;i++){
        printf("%-10d %-25s %-18s %-10.2f\n",emp[i].id,emp[i].name,emp[i].designation,emp[i].salary);
    }
}

void highestSalary(Employee emp[], int n){
    int i, pos = 0;
    float maxSal = emp[0].salary;

    for(i=1;i<n;i++){
        if(emp[i].salary > maxSal){
            maxSal = emp[i].salary;
            pos = i;
        }
    }

    printf("\nEmployee With Highest Salary:\n");
    printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
            emp[pos].id, emp[pos].name, emp[pos].designation, emp[pos].salary);
}

void search(Employee emp[], int n){
    int option,i,searchID,found=0,index=0;
    char searchName[100];

    printf("\nSearch by\n1. Name\n2. ID\nEnter choice: ");
    scanf("%d",&option);

    if(option==1){
        printf("Enter Name: ");
        scanf(" %[^\n]",searchName);

        for(i=0;i<n;i++){
            if(strcmp(emp[i].name,searchName)==0){
                found=1; index=i; break;
            }
        }
    }
    else if(option==2){
        printf("Enter ID: ");
        scanf("%d",&searchID);

        for(i=0;i<n;i++){
            if(emp[i].id == searchID){
                found=1; index=i; break;
            }
        }
    }

    if(found){
        printf("\nID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                emp[index].id, emp[index].name, emp[index].designation, emp[index].salary);
    } else printf("\nNot Found\n");
}

void applyBonus(Employee emp[], int n){
    float limit;
    printf("\nEnter Salary Threshold: ");
    scanf("%f",&limit);

    for(int i=0;i<n;i++){
        if(emp[i].salary < limit)
            emp[i].salary += emp[i].salary * 0.10;
    }

    printf("Bonus Applied Successfully.\n");
}

int main(){
    Employee emp[100];
    int n,choice,i;

    printf("Enter Number of Employees: ");
    scanf("%d",&n);

    for(i=0;i<n;i++){
        printf("\nEmployee %d\n",i+1);

        printf("ID: ");
        scanf("%d",&emp[i].id);

        printf("Name: ");
        scanf(" %[^\n]",emp[i].name);

        printf("Designation: ");
        scanf(" %[^\n]",emp[i].designation);

        printf("Salary: ");
        scanf("%f",&emp[i].salary);
    }

    do{
        printf("\nMenu:\n1.Display All\n2.Highest Salary\n3.Search Employee\n4.Apply Bonus\n5.Exit\nChoice: ");
        scanf("%d",&choice);

        switch(choice){
            case 1: showEmployees(emp,n); break;
            case 2: highestSalary(emp,n); break;
            case 3: search(emp,n); break;
            case 4: applyBonus(emp,n); break;
            case 5: return 0;
            default: printf("Invalid Choice!\n");
        }
    }while(choice!=5);

    return 0;
}
