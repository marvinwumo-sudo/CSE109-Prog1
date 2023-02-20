#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>


int file_exists(char* path) {
    if (access(path, X_OK) == 0) {
        return 1;
    }
    return 0;
}

int main(int argc, char** argv) {
   int returnvalue = 0;
    int print_all = 0;
    
   // char path_buf[1000];
    //strncpy(path_buf, path_env, 999);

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

    char* path_env = getenv("PATH");

    char* dirtok ;
    dirtok= strtok(path_env, ":");
    int dir_count =0;
    while (dirtok != NULL) {
      dir_count++;
      dirtok = strtok(NULL, ":");

    }
}



