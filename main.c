#include "headers.h"
#include "prompt.h"
#include "warp.h"
#include "peek.h"
#include "seek.h"


PastCommand pastCommands[MAX_PAST_COMMANDS];
int numPastCommands = 0;

char prev_path[4096];
char home_dir[4096];
char curr_path[4096];


 char prev_path[4096];
char prev1[4096];


void executeCommand(char *command, char **arguments) {
    pid_t pid = fork();
    
    if (pid == 0) {
        // Child process
        execvp(command, arguments);
        perror("execvp"); // Will print an error if execvp fails
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        // Parent process
        wait(NULL); // Wait for the child process to complete
    } else {
        perror("fork"); // Will print an error if fork fails
    }
}

void executePastCommand(int index) {
    if (index >= 1 && index <= numPastCommands) {
      //  printf("# output of %s\n", pastCommands[index - 1].command);
        system(pastCommands[index - 1].command);
    }
}


void handlePastEvents(const char *command, const char *arguments, char *primitives[]) {
    if (arguments != NULL && strcmp(arguments, "purge") == 0) {
        numPastCommands = 0; // Clear past commands
    } else if (arguments != NULL && strncmp(arguments, "execute", 7) == 0) {
        int index = atoi(primitives[2]);
        if (index > 0) {
            executePastCommand(index);
            return;
        }
    } else {
        // Print stored past commands
        for (int i = 0; i < numPastCommands; i++) {
            printf("%s", pastCommands[i].command);
        }
    }
}


void addPastCommand(const char *commands) {
   // printf("1\n");
    if (numPastCommands >= MAX_PAST_COMMANDS) {
        // Shift old commands to make space for new ones
        for (int i = 0; i < MAX_PAST_COMMANDS - 1; i++) {
            strcpy(pastCommands[i].command, pastCommands[i + 1].command);
          //  strcpy(pastCommands[i].arguments, pastCommands[i + 1].arguments);
        }
        numPastCommands--;
    }

    if(numPastCommands==0){
      //  printf("2\n");
        strcpy(pastCommands[numPastCommands].command, commands);
        numPastCommands++;
        return;
    }
   // printf("1\n");
   // printf("%s",pastCommands[0].command);

    if(strcmp(pastCommands[numPastCommands-1].command,commands)==0){
      //  printf("2\n");
        return;}
       // printf("3\n");
    strcpy(pastCommands[numPastCommands].command, commands);
  //  strcpy(pastCommands[numPastCommands].arguments, arguments);
    numPastCommands++;
}

void finding_function(){
       char input[4096];
       char store[4096];
    fgets(input, 4096, stdin);
    strcpy(store,input);
    //printf("%s",store);
    // printf("1\n");
    // printf("%s\n",input);
    input[strcspn(input, "\n")] = '\0';

    char *primitives[200];
    int x = 0;
    char *part = strtok(input, " \t");
    while (part != NULL)
    {
      primitives[x] = part;
      x++;
      part = strtok(NULL, " \t");
    }

    primitives[x] = NULL;

    //   if (strcmp(primitives[0], "pastevents") != 0 && strcmp(input, "") != 0) {
    //    // printf("%s\n",input);
    //    int i=1;
    //    for(i=1;primitives[i]!="pastevents";i++){
    //     addPastCommand(store);
    //    }
        
    // }

    if (strcmp(primitives[0], "sleep") == 0 || strcmp(primitives[0], "echo") == 0) {
        executeCommand(primitives[0], primitives);
        addPastCommand(store);
        return;
    }
   // printf("%s\n",store);

    if (strcmp(primitives[0], "warp") == 0)
    {
        if(primitives[1]==NULL){
        strcpy(curr_path, home_dir);
        printf("%s\n", curr_path);
         strcpy(prev1,prev_path);
         strcpy(prev_path, curr_path);
         addPastCommand(store);
        return;
        }

        if(strcmp(primitives[1],"-")==0){
            strcpy(curr_path,prev1);
            printf("%s\n", curr_path);
            //printf("1\n");
            strcpy(prev1,prev_path);
            strcpy(prev_path, curr_path);
            addPastCommand(store);
        }

        else{
      warp(primitives,home_dir,curr_path);
      strcpy(prev_path, curr_path);
      addPastCommand(store);
      return;}

    }
    else if (strcmp(primitives[0], "peek") == 0)
    {
        peek(primitives, curr_path,home_dir,prev1);
        addPastCommand(store);
        return;

    }
    else if (strcmp(primitives[0],"seek")==0){  
        seek(primitives, curr_path, home_dir);
        addPastCommand(store);
        return;
    }
    //  if (strcmp(primitives[0], "pastevents") != 0 && strcmp(store, "") != 0) {
    //    // printf("%s\n",input);
    //    int i=1;
    //    int x=0;
    //  //  printf("%s\n",primitives[2]);
    //  //  printf("2\n");
    //  int j=1;
// while (j < 15 && primitives[j] != NULL) {
//     if (strcmp(primitives[j], "pastevents") == 0 && primitives[j+1] == NULL) {
//         x = 1;
//         break;
//     }
//     j++;
// }
    //    for(i=1;(strcmp(primitives[i], "pastevents") == 0) && (primitives[i]!=NULL);i++){
    //     // if(primitives[i+1]==NULL){
    //     //     for (int i = 0; i < numPastCommands; i++) {
    //     //     printf("%s", pastCommands[i].command);
    //     // }
    //     // }
    //     if(strcmp(primitives[i+1],"execute")!=0){
    //     x=1;}
    //     else if(strcmp(primitives[i+1],"purge")==0){
    //         numPastCommands = 0;
    //     }
    //    }
    else{

    //    int hasSleep = 0;
    // int hasPastEvents = 0;
    // for (int i = 0; primitives[i] != NULL; i++) {
    //     if (strcmp(primitives[i], "sleep") == 0) {
    //         hasSleep = 1;
    //     }
    //     if ((strcmp(primitives[i], "pastevents") == 0 && primitives[i+1]==NULL) || strcmp(primitives[i+1],"purge")==0) {
    //         hasPastEvents = 1;
    //     }
    // }

    // if(hasPastEvents==1){
    //      for (int i = 0; i < numPastCommands; i++) {
    //         printf("%s", pastCommands[i].command);
    //     }
    // }
    int k=0;
    while(primitives[k]!=NULL){
        if(strcmp(primitives[k],"pastevents")==0 && primitives[k+1]!=NULL && strcmp(primitives[k+1],"purge")==0){
            numPastCommands=0;
        }
        k++;
    }
       if((strcmp(primitives[0], "pastevents") == 0 && primitives[1]==NULL)){
          for (int i = 0; i < numPastCommands; i++) {
           printf("%s", pastCommands[i].command);
         }
    }
       }

    // if (strcmp(primitives[0], "pastevents") == 0) {
    // handlePastEvents(store, primitives[1],primitives);
    // return;}}
    }
     



int main()
{
     int var=0;

    getcwd(home_dir,4096);

    while (1)
    {
        if(var==0){
            strcpy(curr_path,home_dir);
            strcpy(prev_path,home_dir);
            strcpy(prev1,home_dir);
        }
        prompt(var,home_dir,curr_path);
        var++;
        finding_function();
    }
}
