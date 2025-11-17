#include<stdio.h>
#include<stdlib.h>
#include<string.h>
void add(FILE *fp),update(FILE *fp),delete(FILE *fp),search(FILE *fp),display(FILE *fp),saveToFile(FILE *fp);
char recipes[40][50];
int recipecount=0;

int main(){
    FILE *fp;
    fp=fopen("recipes.txt","r+");
    if (fp!=NULL)
    {
        for (int i = 0; i < 40; i++)
        {
            if (fgets(recipes[i],50,fp)==NULL) break;
            recipes[i][strcspn(recipes[i],"\n")]='\0';
            recipecount++;
        }
        fclose(fp);
    }
    
    while (1)
    {
        int choice;
        printf("Recipe Manager\n");
        printf("Menu\n");
        printf("1. Add\n");
        printf("2. Update\n");
        printf("3. Delete\n");
        printf("4. Search\n");
        printf("5. Display\n");
        printf("6. Exit\n");
        printf("Please enter a choice from the menu: ");
        scanf("%d",&choice);
        getchar();
        
        switch (choice)
        {
            case 1: add(fp); break;
            case 2: update(fp); break;
            case 3: delete(fp); break;
            case 4: search(fp); break;
            case 5: display(fp); break;
            case 6: saveToFile(fp); printf("Exiting...\n"); return 0;
            default: printf("Invalid Input\n"); break;
        }
    }
}

void add(FILE *fp){
    printf("Enter recipe name: ");
    char name[50];
    fgets(name,50,stdin);
    name[strcspn(name,"\n")]='\0';
    strcpy(recipes[recipecount],name);
    recipecount++;
    printf("Added successfully!\n");
}

void display(FILE *fp){
    if (recipecount==0) printf("No recipes\n");
    for (int i = 0; i < recipecount; i++)
        printf("%d. %s\n",i+1,recipes[i]);
}

void update(FILE *fp){
    display(fp);
    printf("Enter index to update: ");
    int num;
    scanf("%d",&num);
    getchar();
    if (num<1 || num>recipecount) {
        printf("Invalid Index\n");
        return;
    }
    char newrec[50];
    printf("Enter new name: ");
    fgets(newrec,50,stdin);
    newrec[strcspn(newrec,"\n")]='\0';
    strcpy(recipes[num-1],newrec);
    printf("Updated successfully!\n");
}

void search(FILE *fp){
    printf("Enter recipe to search: ");
    char searcher[50];
    fgets(searcher,50,stdin);
    searcher[strcspn(searcher,"\n")]='\0';
    int found = 0;
    for (int i = 0; i < recipecount; i++) {
        if (strstr(recipes[i], searcher) != NULL) {
            printf("Found: %d. %s\n", i+1, recipes[i]);
            found = 1;
        }
    }
    if (!found) printf("Not Found\n");   
}

void delete(FILE *fp){
    display(fp);
    printf("Enter index to delete: ");
    int index;
    scanf("%d",&index);
    getchar();
    if (index<1 || index>recipecount) {
        printf("Invalid Input\n");
        return;
    }
    for (int i = index-1; i < recipecount-1; i++)
        strcpy(recipes[i],recipes[i+1]);
    recipecount--;
    printf("Deleted successfully!\n");
}

void saveToFile(FILE *fp){
    fp = fopen("recipes.txt","w");
    for(int i=0; i<recipecount; i++)
        fprintf(fp,"%s\n",recipes[i]);
    fclose(fp);
}