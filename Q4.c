#include <stdio.h>
#include<string.h>

struct Book{
    int id;
    int pop;
    int used; // access count for Least recent access
};

int main(){
    int capacity, Q;

    printf("Enter capacity and number of operations: ");
    scanf("%d %d",&capacity,&Q);

    struct Book shelf[100];
    int size = 0;

    for(int i=0;i<100;i++){
        shelf[i].used = -1;
        shelf[i].id = 0;
        shelf[i].pop = 0;
    }

    for(int k=0;k<Q;k++){
        char task[10];

        printf("\nEnter operation (ADD / ACCESS): ");
        scanf("%s",task);

        if(strcmp(task,"ADD")==0){
            int x,y,found=0;

            printf("Enter ID and popularity: ");
            scanf("%d %d",&x,&y);

            // Check if book exists so Update
            for(int i=0;i<capacity;i++){
                if(shelf[i].used!=-1 && shelf[i].id==x){
                    shelf[i].pop = y;
                    shelf[i].used++;       // accessed
                    found=1;
                    break;
                }
            }

            if(found) continue;

            // If space available thn add new
            if(size<capacity){
                shelf[size].id=x;
                shelf[size].pop=y;
                shelf[size].used=1;
                size++;
            }
            else{  // full so remove least accessed
                int pos=0;
                for(int i=1;i<capacity;i++){
                    if(shelf[i].used < shelf[pos].used)
                        pos=i;
                }
                shelf[pos].id=x;
                shelf[pos].pop=y;
                shelf[pos].used=1;   // new item
            }
        }

        else if(strcmp(task,"ACCESS")==0){
            int x,found=0;

            printf("Enter ID to access: ");
            scanf("%d",&x);

            for(int i=0;i<capacity;i++){
                if(shelf[i].used!=-1 && shelf[i].id==x){
                    printf("%d\n",shelf[i].pop);
                    shelf[i].used++;   // access increases usage
                    found=1;
                    break;
                }
            }
            if(!found) printf("-1\n");
        }
    }

    return 0;
}
