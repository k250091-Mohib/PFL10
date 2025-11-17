#include<stdio.h>
#include<stdlib.h>
#include<string.h>
void appender(char titles[10][35]);
int main(){
    char titles[10][35] = {0};
    FILE *fp;
    char choice;
    int songCount = 0;
    
    fp = fopen("playlist.txt", "w");
    if(fp == NULL) {
        printf("ERROR: Cannot create playlist.txt file!\n");
        return 1;
    }
    fclose(fp);
    printf("playlist.txt file created successfully!\n");
    
    printf("Do you want to enter new song titles or read existing ones?\n");
    printf("Input 'w' for writing and 'r' for reading: ");
    scanf(" %c", &choice);
    getchar();
    
    if(choice == 'w'){
        int num;
        printf("How many songs do you want to enter (1-10): ");
        scanf("%d", &num);
        getchar();
        
        if(num <= 0 || num > 10){
            printf("Invalid input. You can enter 1 to 10 songs\n");
            return 1;
        }
        
        fp = fopen("playlist.txt", "w");
        if(fp == NULL){
            printf("Error opening file!\n");
            return 1;
        }
        
        for(int i = 0; i < num; i++){
            printf("Enter song title %d: ", i+1);
            fgets(titles[i], 35, stdin);
            titles[i][strcspn(titles[i], "\n")] = 0;
            fprintf(fp, "%s\n", titles[i]);
            songCount++;
        }
        fclose(fp);
        printf("%d songs saved to playlist.txt\n", songCount);
    }
    else if(choice == 'r'){
        fp = fopen("playlist.txt", "r");
        if(fp == NULL){
            printf("Error reading file!\n");
            return 1;
        }
        
        int i = 0;
        while(i < 10 && fgets(titles[i], 35, fp)){
            titles[i][strcspn(titles[i], "\n")] = 0;
            i++;
            songCount++;
        }
        fclose(fp);
        
        if(songCount == 0){
            printf("No songs in playlist yet!\n");
        } else {
            printf("Songs in playlist:\n");
            for(int i = 0; i < songCount; i++){
                printf("%d. %s\n", i+1, titles[i]);
            }
        }
    }
    else{
        printf("Invalid option\n");
        return 1;
    }
    
    printf("Do you wish to add, delete, update or search for a song title (y/n)?: ");
    scanf(" %c", &choice);
    getchar();
    
    if(choice == 'y' || choice == 'Y'){
        appender(titles);
    }
    
    songCount = 0;
    for(int i = 0; i < 10; i++){
        if(titles[i][0] != '\0'){
            songCount++;
        }
    }
    
    for(int i = 0; i < songCount-1; i++){
        for(int j = i+1; j < songCount; j++){
            if(strcmp(titles[i], titles[j]) > 0){
                char temp[35];
                strcpy(temp, titles[i]);
                strcpy(titles[i], titles[j]);
                strcpy(titles[j], temp);
            }
        }
    }
    
    printf("\nFinal Playlist (Alphabetical Order):\n");
    if(songCount == 0){
        printf("Playlist is empty!\n");
    } else {
        for(int i = 0; i < songCount; i++){
            printf("%d. %s\n", i+1, titles[i]);
        }
    }
    
    fp = fopen("playlist.txt", "w");
    if(fp != NULL){
        for(int i = 0; i < songCount; i++){
            fprintf(fp, "%s\n", titles[i]);
        }
        fclose(fp);
        printf("Final playlist saved to playlist.txt\n");
    }
    
    return 0;
}

void appender(char titles[10][35]){
    char func[10];
    
    printf("\n--- Song Management ---\n");
    
    while(1){
        printf("\nEnter function (add/delete/update/search/exit): ");
        scanf("%s", func);
        getchar();
        
        if(strcmp(func, "add") == 0){
            int emptySlot = -1;
            for(int i = 0; i < 10; i++){
                if(titles[i][0] == '\0'){
                    emptySlot = i;
                    break;
                }
            }
            
            if(emptySlot == -1){
                printf("Playlist full! Maximum 10 songs.\n");
                continue;
            }
            
            printf("Enter new song title: ");
            fgets(titles[emptySlot], 35, stdin);
            titles[emptySlot][strcspn(titles[emptySlot], "\n")] = 0;
            printf("Song added successfully!\n");
        }
        else if(strcmp(func, "delete") == 0){
            printf("Current songs:\n");
            int count = 0;
            for(int i = 0; i < 10; i++){
                if(titles[i][0] != '\0'){
                    printf("%d. %s\n", i+1, titles[i]);
                    count++;
                }
            }
            
            if(count == 0){
                printf("No songs to delete!\n");
                continue;
            }
            
            int num;
            printf("Enter song number to delete: ");
            scanf("%d", &num);
            getchar();
            
            if(num < 1 || num > 10 || titles[num-1][0] == '\0'){
                printf("Invalid song number!\n");
                continue;
            }
            
            titles[num-1][0] = '\0';
            printf("Song deleted successfully!\n");
        }
        else if(strcmp(func, "update") == 0){
            printf("Current songs:\n");
            int count = 0;
            for(int i = 0; i < 10; i++){
                if(titles[i][0] != '\0'){
                    printf("%d. %s\n", i+1, titles[i]);
                    count++;
                }
            }
            
            if(count == 0){
                printf("No songs to update!\n");
                continue;
            }
            
            int num;
            printf("Enter song number to update: ");
            scanf("%d", &num);
            getchar();
            
            if(num < 1 || num > 10 || titles[num-1][0] == '\0'){
                printf("Invalid song number!\n");
                continue;
            }
            
            printf("Enter new title: ");
            fgets(titles[num-1], 35, stdin);
            titles[num-1][strcspn(titles[num-1], "\n")] = 0;
            printf("Song updated successfully!\n");
        }
        else if(strcmp(func, "search") == 0){
            char search[35];
            printf("Enter song title to search: ");
            fgets(search, 35, stdin);
            search[strcspn(search, "\n")] = 0;
            
            int found = 0;
            for(int i = 0; i < 10; i++){
                if(titles[i][0] != '\0' && strstr(titles[i], search) != NULL){
                    printf("Found: %d. %s\n", i+1, titles[i]);
                    found = 1;
                }
            }
            if(!found){
                printf("No songs found with that title!\n");
            }
        }
        else if(strcmp(func, "exit") == 0 || strcmp(func, "-1") == 0){
            printf("Exiting song management...\n");
            break;
        }
        else{
            printf("Invalid function! Use: add/delete/update/search/exit\n");
        }
    }
}