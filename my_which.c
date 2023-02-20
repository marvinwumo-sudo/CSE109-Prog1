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





