#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


int file_exists(char* path) {
    if (access(path, X_OK) == 0) {
        return 1;
    }
    return 0;
}



int main(int argc, char** argv) {
    int print_all = 0;
    char* path_env = getenv("PATH");
    char path_buf[1000];
    strncpy(path_buf, path_env, 999);

    int i = 1;
    while (i < argc && argv[i][0] == '-') {
        if (strcmp(argv[i], "-a") == 0) {
            print_all = 1;
        } else {
            printf("my_which: an invalid option is specified -- '%s'\n", argv[i]);
            return 2;
        }
        i++;
    }

    if (i == argc) {
        printf("my_which: one or more specified commands is nonexistent or not executable\n");
        return 1;
    }

    char* dir = strtok(path_buf, ":");
    int found = 0;
    while (dir != NULL) {
        for (int j = i; j < argc; j++) {
            char file_path[1000];
            //strcpy(file_path, dir);
           // strcat( file_path, argv[j]);
           //char* path = file_path;
             snprintf(file_path, 1000, "%s/%s", dir, argv[j]);
            if (file_exists(file_path)) {
                
                printf("%s\n", file_path);
                found++;
                if(print_all==0){
                  continue;
                }
                
            }
            
        }
        dir = strtok(NULL, ":");
        
    }

    if (found==0) {
        return 1;
    }

    return 0;
}


