#include<stdio.h>
#include<string.h>
#include<stdlib.h>
void add(FILE *fp),search(FILE *fp),update(FILE *fp),delete(FILE *fp),display(FILE *fp),savetofile(FILE *fp);
#define maxtitle 10
#define titledesc 50
char episodes[maxtitle][titledesc];
int counttitle=0;

int string_length(char *str) {
    char *ptr = str;
    while(*ptr != '\0') {
        ptr++;
    }
    return ptr - str;
}

int main(){
    FILE *fp;
    fp=fopen("episodes.txt","r+");
    if (fp!=NULL)
    {
        for (int i = 0; i < maxtitle; i++)
        {
            if(fgets(episodes[i],titledesc,fp)==NULL)break;
            episodes[i][strcspn(episodes[i],"\n")]='\0';
            counttitle++;
        }
        fclose(fp);
    }
    printf("Podcast Title Manager\n");
    printf("Menu\n");
    while (1)
    {
        printf("1. Add a title\n");
        printf("2. Update a title\n");
        printf("3. Search for a title\n");
        printf("4. delete a title\n");
        printf("5. display titles\n");
        printf("6. Exit\n");
        int choice;
        printf("Enter a choice from the menu: ");
        scanf("%d",&choice);
        getchar();
        switch (choice)
        {
            case 1:add(fp);break;
            case 2:update(fp);break;
            case 3:search(fp);break;
            case 4:delete(fp);break;
            case 5:display(fp);break;
            case 6:savetofile(fp);printf("Exiting......\n");return 0;
            default:printf("Invalid Input\n");break;
        }
    }
}

void display(FILE *fp){
    if (counttitle==0)
    {
        printf("No titles to display\n");
        return;
    }
    for (int i = 0; i < counttitle; i++)
    {
        printf("%d. %s\n",i+1,episodes[i]);
    }   
}

void add(FILE *fp){
    if (counttitle>=maxtitle)
    {
        printf("Storage Full\n");
        return;
    }
    printf("Enter the title of the episode: ");
    char newtitle[50];
    fgets(newtitle,50,stdin);
    newtitle[strcspn(newtitle,"\n")]='\0';
    strcpy(episodes[counttitle],newtitle);
    counttitle++;  
    printf("Title Added sucessfully\n");
}

void update(FILE *fp){
    display(fp);
    if(counttitle == 0) return;
    
    printf("Please enter the index of the title you want to update: ");
    int index;
    scanf("%d",&index);
    getchar();
    if (index<1 || index>counttitle)
    {
        printf("Invalid Index.\n");
        return;
    }
    char newtitle[50];
    printf("Enter the updated title: ");
    fgets(newtitle,50,stdin);  
    newtitle[strcspn(newtitle,"\n")]='\0';
    strcpy(episodes[index-1],newtitle);
    printf("Updated Sucessfully!\n");
}

void delete(FILE *fp){
    display(fp);
    if(counttitle == 0) return;
    
    printf("Please enter the index of the title you want to delete: ");
    int index;
    scanf("%d",&index);
    getchar();
    if (index<1 || index>counttitle) 
    {
        printf("Invalid Index.\n");
        return;
    }
    for (int i = index-1; i < counttitle-1; i++)
    {
        strcpy(episodes[i],episodes[i+1]);
    }
    counttitle--;
    printf("Deleted Sucessfully!\n");    
}

void search(FILE *fp){
    printf("Enter the title of the episode you want to search for: ");
    char newtitle[50];
    fgets(newtitle,50,stdin);
    newtitle[strcspn(newtitle,"\n")]='\0';
    int found=0;
    for (int i = 0; i < counttitle; i++)
    {
        if (strcmp(episodes[i],newtitle)==0)
        {
            printf("Found %d. %s\n",i+1,episodes[i]);
            found=1;
        }
    }
    if(!found)printf("Not Found\n");
}

void savetofile(FILE *fp){
    fp=fopen("episodes.txt","w");
    if (fp==NULL)
    {
        printf("Error Opening File\n");
        return;
    }
    for (int i = 0; i < counttitle; i++)
    {
        fprintf(fp,"%s\n",episodes[i]);
    }
    fclose(fp);
    printf("Contents Saved to file\n");    
}