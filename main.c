#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <sys/dirent.h>
#include <time.h>
#include <sys/stat.h>

#define path "/Users/kacper/Downloads"

// #ifdef __APPLE__
// #ifndef st_mtime
// #define st_mtime st_mtimespec.tv_sec
// #endif
// #endif


// char *get_last_modified(char *file) {
//     struct tm *clock;
//     struct stat attr;

//     stat(file, &attr);
//     clock = gmtime(&(attr.st_atime));

//     return asctime(clock);
// }

int main(void){
    // while(1){
    // }

    struct dirent *de;
    FILE *f;
    f = fopen("text.txt", "w");

    DIR *dr = opendir(path);

    while((de = readdir(dr)) != NULL){
        char * point = de->d_name;
        
        if((point = strchr(de->d_name, '.')) != NULL){
            // if((strcmp(point, ".zip") == 0) || (strcmp(point, ".pdf")== 0)){
            if(strcmp(point, ".pdf") == 0){
                printf("%s\n", de->d_name);

                // FILE *tempfile = fopen(de->d_name, "r");
                // fprintf(f, "%s\t%s\n", get_last_modified(de->d_name), de->d_name);
                // fprintf(f, "Some crazy text\n");
            }
        }

    }

    closedir(dr);


    return 0;
}