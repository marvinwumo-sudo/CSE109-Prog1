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


    //int found[argc-i];
    //if(print_all==1){
      
       // while (dir != NULL) {
        for (int j = i; j < argc; j++) {
            
            int found = 0;
            dirtok = path_env;
            for (int x = 0; x < dir_count; x++){
               char file_path[1000];
               strcpy(file_path,dirtok);
               int endnumber = strlen(file_path)-1;
               char last = file_path[endnumber];
               if(last !='/'){
                  strcat(file_path,"/");

               }
               strcat(file_path,argv[j]);
               if (file_exists(file_path)==1) {
                  found = 1;
                  printf("%s\n", file_path);

                  if(print_all==0){
                     break;
                  }

               }
               dirtok += strlen(dirtok)+1;


            }
            if(found ==0){
               returnvalue = 1;
            }

           // snprintf(file_path, 1000, "%s/%s", dir, argv[j]);
           // if (file_exists(file_path)) {
               /*if(print_all==0){
               int total=0;
               for(int x=0;x<argc-i;x++){
                  total = total+found[x];

               }
               if(total =argc-i){
                  break;

               }

            }*/
                //found[j-i] =1;
                
                //printf("%s\n", file_path);
                
            }
            
       // }
        //dir = strtok(NULL, ":");
        

      

//}
   /*}

    else{
          
          
        while (dir != NULL) {
         for (int j = i; j < argc; j++) {
        
            char file_path[1000];
            snprintf(file_path, 1000, "%s/%s", dir, argv[j]);
            if (file_exists(file_path)) {
               if(found[j-i]==1){
                  break;
               }
                found[j-i] =1;
                
                printf("%s\n", file_path);
                
                
                
            }
            
        }
        dir = strtok(NULL, ":");
        
    }

    }
    


for(int j=0;i<argc-i;j++){
   if (!found[j]==1) {
        return 1;
    }

}*/
    

    return returnvalue;
}


