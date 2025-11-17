#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define maxlevel 10
#define desc 50
void display(), add(), search(), update(), delete();
char levels[maxlevel][desc];
int levelcounter = 0;

int countWords(char *str) {
    int count = 0, inWord = 0;
    for(int i = 0; str[i]; i++) {
        if(str[i] == ' ' || str[i] == '\t' || str[i] == '\n') {
            if(inWord) count++;
            inWord = 0;
        } else {
            inWord = 1;
        }
    }
    if(inWord) count++;
    return count;
}

int main(){
    FILE *fp;
    fp = fopen("levels.txt", "r");
    if (fp != NULL) {
        levelcounter = 0;
        while(levelcounter < maxlevel && fgets(levels[levelcounter], desc, fp)) {
            levels[levelcounter][strcspn(levels[levelcounter], "\n")] = 0;
            levelcounter++;
        }
        fclose(fp);
    }
    
    printf("Mobile Game Level Tracker\n");
    int choice;
    while (1) {
        printf("\nMenu\n");
        printf("1. Display Levels\n");
        printf("2. Add new level\n");
        printf("3. Search for a level\n");
        printf("4. Update a level\n");
        printf("5. Delete a level\n");
        printf("6. Exit and save\n");
        printf("Please enter a choice from the menu: ");
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1: display(); break;
            case 2: add(); break;
            case 3: search(); break;
            case 4: update(); break;
            case 5: delete(); break;
            case 6: {
                FILE *fp = fopen("levels.txt", "w");
                for(int i = 0; i < levelcounter; i++) {
                    fprintf(fp, "%s\n", levels[i]);
                }
                fclose(fp);
                printf("Saved %d levels. Exiting........\n", levelcounter);
                return 0;
            }
            default: printf("Invalid Input.\n"); break;
        }
    }
}

void display(){
    if(levelcounter == 0) {
        printf("No levels available.\n");
        return;
    }
    printf("\nCurrent Levels:\n");
    for(int i = 0; i < levelcounter; i++) {
        printf("%d. %s\n", i+1, levels[i]);
    }
}

void add(){
    if(levelcounter >= maxlevel) {
        printf("Storage full.\n");
        return;
    }
    
    printf("Enter level description: ");
    char newLevel[desc];
    fgets(newLevel, desc, stdin);
    newLevel[strcspn(newLevel, "\n")] = 0;
    
    if(countWords(newLevel) > 7) {
        printf("Error: Maximum 7 words allowed.\n");
        return;
    }
    
    strcpy(levels[levelcounter], newLevel);
    levelcounter++;
    printf("Level added successfully.\n");
}

void search(){
    printf("Please enter a level to search: ");
    char searchlevel[desc];
    fgets(searchlevel, desc, stdin);
    searchlevel[strcspn(searchlevel, "\n")] = 0;
    
    int found = 0;
    for(int i = 0; i < levelcounter; i++) {
        if(strstr(levels[i], searchlevel) != NULL) {
            printf("Found: %d. %s\n", i+1, levels[i]);
            found = 1;
        }
    }
    if(!found) printf("Level not found.\n");
}

void update(){
    if(levelcounter == 0) {
        printf("No levels to update.\n");
        return;
    }
    
    display();
    printf("Enter level index to update (1-%d): ", levelcounter);
    int index;
    scanf("%d", &index);
    getchar();
    
    if(index < 1 || index > levelcounter) {
        printf("Invalid Index\n");
        return;
    }
    
    printf("Enter new level: ");
    char newLevel[desc];
    fgets(newLevel, desc, stdin);
    newLevel[strcspn(newLevel, "\n")] = 0;
    
    if(countWords(newLevel) > 7) {
        printf("Error: Maximum 7 words allowed.\n");
        return;
    }
    
    strcpy(levels[index-1], newLevel);
    printf("Level updated successfully.\n");
}

void delete(){
    if(levelcounter == 0) {
        printf("No levels to delete.\n");
        return;
    }
    
    display();
    printf("Enter level index to delete (1-%d): ", levelcounter);
    int index;
    scanf("%d", &index);
    getchar();
    
    if(index < 1 || index > levelcounter) {
        printf("Invalid Index\n");
        return;
    }
    
    for(int i = index-1; i < levelcounter-1; i++) {
        strcpy(levels[i], levels[i+1]);
    }
    levelcounter--;
    printf("Level deleted successfully.\n");
}