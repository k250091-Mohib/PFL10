#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#define maxtag 10
#define maxword 7
void add(FILE *fp),update(FILE *fp),search(FILE *fp),delete(FILE *fp),savetofile(FILE *fp),display(FILE *fp);
char tags[maxtag][50];
int tagcount=0;

int wordcounter(char *str){
    int count=0,inword=0;
    for (int i = 0; str[i]; i++)
    {
        if (str[i]==' '||str[i]=='\n'||str[i]=='\t')
        {
            if(inword) count++;
            inword=0;
        }
        else inword=1;
    }
    if(inword) count++;
    return count;
}

int main(){
    FILE *fp;
    fp=fopen("tags.txt","r+");
    if (fp!=NULL)
    {
        for (int i = 0; i < maxtag; i++)
        {
            if(fgets(tags[i],50,fp)==NULL)break;
            tags[i][strcspn(tags[i],"\n")]='\0';
            tagcount++;
        }
        fclose(fp);
    }
    printf("Digital Camera Tags\n");
    printf("Menu\n");
    while (1)
    {
        printf("1. Add a tag\n");
        printf("2. Update a tag\n");
        printf("3. Search for a tag\n");
        printf("4. Delete a tag\n");
        printf("5. Display\n");
        printf("6. Exit\n");
        int choice;
        printf("Please enter a choice: ");
        scanf("%d",&choice);
        getchar();
        switch (choice)
        {
        case 1:add(fp);break;
        case 2:update(fp);break;
        case 3:search(fp);break;
        case 4:delete(fp);break;
        case 5:display(fp);break;
        case 6:savetofile(fp);printf("Exiting.....\n");return 0;
        default:printf("Invalid Input");break;
        }
    }
}

void display(FILE *fp){
    if (tagcount==0)
    {
        printf("No tags to display\n");
        return;
    }
    for (int i = 0; i < tagcount; i++)
    {
        printf("%d. %s\n",i+1,tags[i]);
    }
}

void add(FILE *fp){
    if(tagcount >= maxtag) {
        printf("No storage left\n");
        return;
    }
    printf("Enter Tag to save: ");
    char newtag[50];
    fgets(newtag,50,stdin);
    newtag[strcspn(newtag,"\n")]='\0';
    if(wordcounter(newtag)>7 || wordcounter(newtag)<5){
        printf("Tag should be between 5-7 words\n");
        return;
    }
    strcpy(tags[tagcount],newtag);
    tagcount++;
    printf("Tag added sucessfully\n");
}

void delete(FILE *fp){
    display(fp);
    if(tagcount == 0) return;
    
    printf("Enter the index to delete the tag: ");
    int index;
    scanf("%d",&index);
    getchar();
    if (index<1 || index>tagcount)
    {
        printf("Invalid.\n");
        return;
    }
    for (int i = index-1; i < tagcount-1; i++)
    {
        strcpy(tags[i],tags[i+1]);
    }
    tagcount--;
    printf("Tag deleted sucessfully!\n");
}

void search(FILE *fp){
    printf("Please enter the tag you want to search for: ");
    char newtag[50];
    fgets(newtag,50,stdin);
    newtag[strcspn(newtag,"\n")]='\0';

    int found=0;
    for (int i = 0; i < tagcount; i++)
    {
        if (strstr(tags[i],newtag)!=NULL)
        {
            printf("Found %d. %s\n",i+1,tags[i]);
            found=1;
        }
    }
    if(found==0) printf("Not Found\n");
}

void update(FILE *fp){
    display(fp);
    if(tagcount == 0) return;
    
    printf("Enter the index of the tag you want to update: ");
    int index;
    scanf("%d",&index);
    getchar();
    if (index<1 || index>tagcount)
    {
        printf("Invalid Index.\n");
        return;
    }
    printf("Enter the new tag: ");
    char newtag[50];
    fgets(newtag,50,stdin);
    newtag[strcspn(newtag,"\n")]='\0';
    if (wordcounter(newtag)>7 || wordcounter(newtag)<5)
    {
        printf("Invalid Tag\n");
        return;
    }
    strcpy(tags[index-1],newtag);
    printf("Tag updated sucessfully\n");   
}

void savetofile(FILE *fp){
    fp=fopen("tags.txt","w");
    if (fp==NULL)
    {
        printf("Error in opening file.\n");
        return;
    }
    
    for (int i = 0; i < tagcount; i++)
    {
        fprintf(fp,"%s\n",tags[i]);
    }
    fclose(fp);
    printf("Text saved to file sucessfully!\n");
}