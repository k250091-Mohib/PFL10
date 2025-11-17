#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#define maxaff 10
#define maxword 7
char affirmations[maxaff][50];
int affcount = 0;
void add(FILE *fp),update(FILE *fp),search(FILE *fp),delete(FILE *fp),savetofile(FILE *fp),display(FILE *fp);

int wordcounter(char *str){
    int count=0,inword=0;
    for (int i = 0;str[i] ; i++)
    {
        if (str[i]==' '||str[i]=='\n'||str[i]=='\t')
        {
            if (inword) count++;
            inword=0;
        }
        else inword=1;
    }
    if (inword) count++;
    return count;
    
}

int main(){
    FILE *fp;
    fp=fopen("affirm.txt","r+");
    if (fp!=NULL)
    {
        for (int i = 0; i < maxaff; i++)
        {
            if (fgets(affirmations[i],50,fp)==NULL) break;
            affirmations[i][strcspn(affirmations[i],"\n")]='\0';
            affcount++;
        }
        fclose(fp);
    }

    while (1)
    {
        printf("Daily Affirmations\n");
        printf("Menu\n");
        printf("1. Add Affirmation\n");
        printf("2. Update Affirmation\n");
        printf("3. Search for Affirmation\n");
        printf("4. Delete Affirmation\n");
        printf("5. Display\n");
        printf("6. Exit\n");
        printf("Please enter a choice from the menu\n");
        int choice;
        scanf("%d",&choice);
        getchar();
        switch (choice)
        {
            case 1:add(fp);break;
            case 2:update(fp);break;
            case 3:search(fp);break;
            case 4:delete(fp);break;
            case 5:display(fp);break;
            case 6:savetofile(fp);printf("Exiting....\n");return 0;
            default:printf("Invalid Input\n");break;
        }
    }
}

void add(FILE *fp){
    if (affcount>=maxaff)
    {
        printf("No storage left\n");
        return;
    }
    char newaff[50];
    printf("Enter the new affirmation: ");
    fgets(newaff,50,stdin);
    newaff[strcspn(newaff,"\n")]='\0';
    if (wordcounter(newaff)>7)
    {
        printf("Too Long. Max 7 words\n");
        return;
    }
    strcpy(affirmations[affcount],newaff);
    affcount++;
    printf("Affirmation Added Succesfully\n");

}

void display(FILE *fp){
    for (int i = 0; i < affcount; i++)
    {
        printf("%d. %s\n",i+1,affirmations[i]);
    }
}

void update(FILE *fp){
    display(fp);
    int index;
    printf("Enter the index of the affirmation to update: ");
    scanf("%d",&index);
    getchar();
    if (index < 1 || index > affcount) {
        printf("Invalid index\n");
        return;
    }
    char newaff[50];
    printf("Enter new affirmation: ");
    fgets(newaff,50,stdin);
    newaff[strcspn(newaff,"\n")]='\0';
    if (wordcounter(newaff)>7)
    {
        printf("Too long. Max 7 words\n");
        return;
    }
    strcpy(affirmations[index-1],newaff);
    printf("Affirmation updated successfully\n");
}

void search(FILE *fp){
    char newaff[50];
    printf("Enter the Affirmation you want to search: ");
    fgets(newaff,50,stdin);
    newaff[strcspn(newaff,"\n")]='\0';
    int found = 0;
    for (int i = 0; i < affcount; i++)
    { 
        if (strstr(affirmations[i], newaff) != NULL)
        {
            printf("Found at position %d: %s\n",i+1,affirmations[i]);
            found=1;
        }
    }
    if(found==0)printf("Not Found\n");
}

void delete(FILE *fp){
    display(fp);
    int index;
    printf("Please enter the index of the affirmation you want to delete: ");
    scanf("%d",&index);
    getchar();
    if (index<1 || index>affcount)
    {
        printf("Invalid.\n");
        return;
    }
    
    for (int i = index-1; i < affcount-1; i++)
    {
        strcpy(affirmations[i],affirmations[i+1]);
    }
    affcount--;
    printf("Affirmation deleted successfully\n");
}

void savetofile(FILE *fp) {
    fp = fopen("affirm.txt", "w");
    if (fp == NULL) {
        printf("Error saving to file\n");
        return;
    }
    for (int i = 0; i < affcount; i++) {
        fprintf(fp, "%s\n", affirmations[i]);
    }
    fclose(fp);
    printf("Affirmations saved to file\n");
}