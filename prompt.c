#include "headers.h"
#include "prompt.h"


char now[4096];

void present_directory(char* current_dir){
    if (getcwd(current_dir, MAX_PATH_LENGTH) == NULL)
    {
        perror("getcwd");
        exit(EXIT_FAILURE);
    }
}

void prompt(int var,char* home,char* path){
        char username[U_NAME];
    char systemname[S_NAME];
    char current_dir[MAX_PATH_LENGTH];

    uid_t uid = geteuid();
    struct passwd *pw = getpwuid(uid);
    strncpy(username, pw->pw_name, U_NAME);
    gethostname(systemname, S_NAME);
    present_directory(current_dir);

    if (strlen(home) > strlen(path)){
        if (*path != '\0'){
            printf("<%s@%s:%s> ", username, systemname,path);    
        }
        else{
            printf("<%s@%s:%s> ", username, systemname, "/");
        }}

    else if(var==0){
        if(strcmp(home,path)==0){
            printf("<%s@%s:%s> ", username, systemname, "~");
        }
    else{
        int com_length = 0;
        char res[4096];
        res[0] = '~';
        while (current_dir[com_length] == home[com_length])
        {
            com_length++;
        }
    
        strcpy(now, current_dir + com_length);
        strcat(res,now);
  
      
        for (int i = 0; i < com_length; i++)
        {
            res[i] = '\0';
        }
        for (int i = 0; i < com_length; i++)
        {
            now[i] = '\0';
        }

         }
        
    }
    else
    {
        int len = 0;
        char *result;
        result = malloc(4096 * sizeof(char));
        result[0] = '~';
        if (strcmp(path, home) == 0)
        {
            printf("<%s@%s:%s> ", username, systemname, "~");
          
        }
        else
        {
            while (path[len] == home[len])
            {
                len++;
            }
            strcpy(now, path + len);
                printf("<%s@%s:%s%s> ", username, systemname, "~",now);

            for (int i = 0; i < len; i++)
            {
                result[i] = '\0';
            }
            for (int i = 0; i < len; i++)
        {
            now[i] = '\0';
        }
        }
    }
}