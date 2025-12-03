#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void insertLine(int index, char *text, int *count, int *cap, char ***lines){
    if(index < 0 || index > *count){
        printf("Invalid Index!\n");
        return;
    }
    if(*count == *cap){
        *cap *= 2;
        char **tmp = realloc(*lines, (*cap)*sizeof(char*));
        if(!tmp){ printf("Realloc Failed\n"); return; }
        *lines = tmp;
    }

    memmove(&(*lines)[index+1], &(*lines)[index], (*count-index)*sizeof(char*));

    (*lines)[index] = malloc(strlen(text)+1);
    if(!(*lines)[index]){ printf("Malloc failed\n"); return; }
    strcpy((*lines)[index], text);

    (*count)++;
}

void deleteLine(char ***lines, int *count, int *cap, int index){
    if(index < 0 || index >= *count){
        printf("Invalid Index!\n");
        return;
    }
    free((*lines)[index]);

    memmove(&(*lines)[index], &(*lines)[index+1], (*count-index-1)*sizeof(char*));
    (*count)--;

    if(*count > 0 && *count <= (*cap)/2){
        int newCap = (*cap)/2;
        if(newCap < 1) newCap = 1;
        char **tmp = realloc(*lines, newCap * sizeof(char*));
        if(tmp){
            *lines = tmp;
            *cap = newCap;
        }
    }
}

void printAll(char **lines, int count){
    printf("\n---- TEXT BUFFER ----\n");
    for(int i=0;i<count;i++)
        printf("%s\n",lines[i]);
}

void saveFile(char **lines, int count){
    FILE *fp = fopen("output.txt","w");
    if(!fp){ printf("File Save Error\n"); return; }

    fprintf(fp,"%d\n",count);
    for(int i=0;i<count;i++)
        fprintf(fp,"%s\n",lines[i]);

    fclose(fp);
}

void loadFile(char ***lines, int *count, int *cap){
    FILE *fp = fopen("output.txt","r");
    if(!fp){ printf("No previous file found. Starting fresh.\n"); return; }

    if(fscanf(fp,"%d\n", count) != 1){ fclose(fp); return; }

    while(*count > *cap){
        *cap *= 2;
        char **tmp = realloc(*lines, (*cap)*sizeof(char*));
        if(!tmp){ fclose(fp); printf("Realloc failed\n"); return; }
        *lines = tmp;
    }

    char buff[1024];
    for(int i=0;i<*count;i++){
        if(!fgets(buff, sizeof(buff), fp)){ fclose(fp); printf("Read error\n"); return; }
        buff[strcspn(buff,"\n")] = 0;
        (*lines)[i] = malloc(strlen(buff)+1);
        if(!(*lines)[i]){ printf("Malloc failed\n"); return; }
        strcpy((*lines)[i], buff);
    }
    fclose(fp);
}

void freeAll(char ***lines, int *count){
    for(int i=0;i<*count;i++)
        free((*lines)[i]);
    free(*lines);
    *lines = NULL;
    *count = 0;
}

int main(){
    int cap=4, count=0, choice, index;
    char input[1024];
    char **lines = malloc(cap*sizeof(char*));
    if(!lines){ printf("Initial malloc failed\n"); return 1; }

    loadFile(&lines, &count, &cap);

    while(1){
        printf("\n1.Add Line\n2.Insert at Index\n3.Delete Line\n4.Show All\n5.Save & Exit\nChoice: ");
        if(scanf("%d",&choice)!=1) break;
        getchar();

        switch(choice){
        case 1:
            printf("Enter Line: ");
            if(!fgets(input, sizeof(input), stdin)) break;
            input[strcspn(input,"\n")] = 0;
            insertLine(count, input, &count, &cap, &lines);
            break;

        case 2:
            printf("Index: ");
            if(scanf("%d",&index)!=1){ getchar(); break; }
            getchar();
            printf("Enter Line: ");
            if(!fgets(input, sizeof(input), stdin)) break;
            input[strcspn(input,"\n")] = 0;
            insertLine(index, input, &count, &cap, &lines);
            break;

        case 3:
            printf("Index to Delete: ");
            if(scanf("%d",&index)!=1){ getchar(); break; }
            deleteLine(&lines, &count, &cap, index);
            break;

        case 4:
            printAll(lines, count);
            break;

        case 5:
            saveFile(lines, count);
            freeAll(&lines, &count);
            return 0;

        default:
            printf("Invalid!\n");
        }
    }

    freeAll(&lines, &count);
    return 0;
}
