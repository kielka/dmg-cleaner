#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define DIR_PATH "/Users/kacper/Downloads"

int main(void){
    // while(1){
        // ... 

        //timesleep 30 minut
    // }

    struct dirent *de;
    FILE *f;
    f = fopen("text.txt", "w");

    DIR *dr = opendir(DIR_PATH);

    while((de = readdir(dr)) != NULL){
        char * point = de->d_name;
        
        if((point = strchr(de->d_name, '.')) != NULL){
            if(strcmp(point, ".pdf") == 0){
                FILE *tempfile = fopen(de->d_name, "r");

                char full[2048];
                snprintf(full, sizeof(full), "%s/%s", DIR_PATH, de->d_name); 

                struct stat st;
                if(stat(full, &st) == -1){
                    perror(full);
                    exit(EXIT_FAILURE);
                }

                char *t = ctime(&st.st_mtime);
                t[strcspn(t, "\n")] = '\0';
                printf("%s\t%s\n", t, de->d_name);
                fprintf(f, "%s\t%s\n", t, de->d_name);

                fclose(tempfile);
            }
        }

    }
    closedir(dr);

    return 0;
}