/*
Description- Minishell is a custom Unix shell written in C, built to understand how a real shell like Bash works under the hood. It reads and parses user input, 
runs built-in commands (cd, pwd, echo, exit, jobs, fg, bg) directly, and runs external commands such as ls and grep in child processes, including pipelines like ls | wc. 
It uses core system calls such as fork, exec, waitpid, pipe, and dup2, and handles signals like Ctrl+C and Ctrl+Z to keep the shell running and manage stopped jobs. 
It also supports a customizable prompt through PS1, and the project teaches process management, inter-process communication, and signal handling in Linux.
*/

#if 1
#include "MAIN_H.h"  // Include the header file containing function declarations and constants
int pid, status, bg_flg;    // Global variables to store the process ID and status of child processes and a flag to indicate if a command is running in the background
proc_list* head=NULL;   // Global pointer to the head of the linked list that tracks stopped background processes

char input_string[50], prompt[50] = "minishell$ ";      // Global variables to store the user input string and the shell prompt, initialized to "minishell$ "

int valide_(char* input_string, char* prompt){      // Function to validate and set a new shell prompt based on user input
    int i=0;
    while(input_string[i]){
        if(input_string[i++]==' '){
            return printf("Invalid input format\n");
        }
    }
    if(strcmp(input_string, "PS1=")==0){
        return printf("invalid or empty new prompt string\n");
    }
    if(input_string[strlen(input_string)-1]!='$') strcat(input_string, "$");    // Ensure the new prompt ends with a '$' character
    strcat(input_string, " ");
    strcpy(prompt, input_string+4);     // Set the new prompt by copying the substring after "PS1=" into the prompt variable
    return 1;
}

int check_command_type(char *command){      // Function to check if the given command is a built-in command, an external command, or an invalid command
    int flg=0, i=0;
    while(builtins[i]){
        if(!strcmp(command, builtins[i])) return BUILTIN;
        i++;
    }
    i=0;
    while(externals[i]){
        if(!strcmp(command, externals[i])) return EXTERNAL;
        i++;
    }
    return NO_COMMAND;
}

void signal_handlr(int signum){     // Signal handler function to manage signals like SIGINT (Ctrl+C) and SIGTSTP (Ctrl+Z)
    if(signum==SIGINT){
        if(pid==0)printf("^C\n"); 
    }    
    if(signum==SIGTSTP){
        if(pid!=0){     // If the signal is SIGTSTP and there is a valid child process running, print "^Z" and insert the process info into the linked list
            printf("^Z\n%s", prompt);
        }
    }
}

void execute_external_commands(char **cmd_arr, int argc){   // Function to execute external commands, including handling of pipelines
    int cmd_idx[argc], cmd_cnt=1;
    cmd_idx[0] = 0;
    if(!strcmp(cmd_arr[argc-1], "|")){      // Check if the last command is NULL, indicating an incomplete command after a pipe
        printf("Insufficient arguments for pipe\n");
        return;
    }
    for(int i=1;cmd_arr[i]!=NULL;i++){
        if(!strcmp(cmd_arr[i], "|")){
            if((i<argc-1) && !strcmp(cmd_arr[i+1], "|")){   // Check for syntax errors in the command input, specifically consecutive pipes
                printf("syntax error near unexpected token '|'\n");
                return;
            }
            cmd_arr[i] = NULL;
            cmd_idx[cmd_cnt++] = i+1;
        }
    }
    if(!strcmp(cmd_arr[argc-1], "&")){
        cmd_arr[argc-1] = NULL;
        bg_flg=1;
    }
    int pid_[cmd_cnt], prev_read = -1;      // Array to store the process IDs of the child processes and a variable to keep track of the read end of the previous pipe
    for(int i=0;i<cmd_cnt;i++){
        int pipefd[2];
        if(i!=cmd_cnt-1)pipe(pipefd);
        pid_[i] = fork();
        if(pid_[i]==0){
            pid = getpid();
            signal(SIGINT, SIG_DFL);
            signal(SIGTSTP, SIG_DFL);
            if(prev_read!=-1){
                dup2(prev_read, 0);     // Redirect the read end of the previous pipe to standard input for the current command
                close(prev_read);
            }
            
            if(i!=cmd_cnt-1){   
                dup2(pipefd[1], 1);     // Redirect standard output to the write end of the current pipe for the current command
                close(pipefd[0]);
                close(pipefd[1]);
            }
            if(execvp(cmd_arr[cmd_idx[i]], &cmd_arr[cmd_idx[i]])==-1) perror("command doesn't exist\n");    // Execute the command using execvp, and print an error message if the command does not exist
            exit(0);
        }
        if(prev_read!=-1) close(prev_read);     // Close the read end of the previous pipe in the parent process to avoid file descriptor leaks
        if(i!=cmd_cnt-1){
            close(pipefd[1]);       // Close the write end of the current pipe in the parent process to avoid file descriptor leaks
            prev_read = pipefd[0];
        }
        // signal(SIGTSTP, SIG_IGN);       // Ignore the SIGTSTP signal in the parent process to prevent it from being stopped when the user presses Ctrl+Z
    }
    for(int i = 0; i < cmd_cnt; i++){       // Wait for all child processes to finish and check their status
        if(!bg_flg)waitpid(pid_[i], &status, WUNTRACED);    
        else printf("PID %d\n", pid_[i]); 
        if(WIFSTOPPED(status)) insert_info(pid_[i], input_string, &head);       // If a child process is stopped, insert its information into the linked list for tracking
    }
}

void delete_first(proc_list** head){    // Function to delete the first node in the linked list of stopped background processes
    if(*head==NULL) return;
    proc_list* del = *head;
    *head = (*head)->link;
    free(del);
}

void print_list(proc_list* head){       // Function to print the list of stopped background processes, displaying their index, status, and command
    proc_list* tmp = head;
    int i=0;
    while(tmp!=NULL){
        printf("[%d]   Stopped\t\t%s\n", ++i, tmp->cmd);
        tmp = tmp->link;
    }
}
void execute_internal_commands(char **cmd_arr, int argc, char* input_string){       // Function to execute built-in commands such as cd, pwd, exit, echo, fg, bg, and jobs
    if(!strcmp(cmd_arr[0], "cd")){      
        if(argc>2){
            printf("cd:too many arguments\n");
            return;
        }
        chdir(cmd_arr[1]);      // Change the current working directory to the specified path, and print an error message if the operation fails
    }
    else if(!strcmp(cmd_arr[0], "pwd")){
        char pwd[4096];
        if(getcwd(pwd, 50)==NULL) perror("pwd");    // Get the current working directory and print it, or print an error message if the operation fails
        else printf("%s\n", pwd);
    }
    else if(!strcmp(cmd_arr[0], "exit")) exit(0);   // Exit the shell program

    else if(!strcmp(cmd_arr[0], "echo")){       // Handle the echo command, which prints the specified arguments to standard output
        if(!strcmp(cmd_arr[1], "$SHELL")){
            char* def_shell = getenv(cmd_arr[1]+1);     // Get the value of the SHELL environment variable and print it, or print an error message if the variable is not set
            if(def_shell==NULL) printf("SHELL variable not set\n");
            else printf("%s\n", def_shell);
        }
        else if(!strcmp(cmd_arr[1], "$$")) printf("%d\n", getpid());    // Print the process ID of the current shell process
        else if(!strcmp(cmd_arr[1], "$?")) printf("%d\n", WEXITSTATUS(status));     // Print the exit status of the last executed command
        else{
            for(int i=1; i<argc; i++) printf("%s ", cmd_arr[i]);    // Print the specified arguments to standard output, separated by spaces
            printf("\n");
        }
    }
    else if(!strcmp(cmd_arr[0], "fg") || !strcmp(cmd_arr[0], "bg")){    // Handle the fg and bg commands, which bring a stopped background process to the foreground or continue it in the background, respectively
        if(head==NULL){
            printf("fg: no such jobs\n");
            return;
        }
        printf("%s", head->cmd);
        kill(head->pid, SIGCONT);   // Send the SIGCONT signal to the stopped process to continue its execution
        if(!strcmp(cmd_arr[0], "fg")){
            printf("\n");
            waitpid(head->pid, &status, WUNTRACED);     // Wait for the process to finish or stop, and check its status
            if(WIFSTOPPED(status)) insert_info(head->pid, input_string, &head);     // If the process is stopped again, insert its information back into the linked list for tracking
            else printf("process completed with status %d\n", WEXITSTATUS(status));    // If the process completed successfully, print its exit status
        }
        else{
            printf("  &\n");
            if(WIFEXITED(status)) printf("process completed with status %d\n", WEXITSTATUS(status));    //
        }
        delete_first(&head);    // Remove the process from the linked list after it has been continued or completed
    }
    else if(!strcmp(cmd_arr[0], "jobs")){   // Handle the jobs command, which lists all stopped background processes
        print_list(head);
    }
    return;
}

void scan_input(char *prompt, char *input_string){  // Function to scan and process user input, determining whether it is a built-in command, an external command, or an invalid command
    if(strlen(input_string)<1) return;
    if(strncmp(input_string, "PS1", 3)==0){     // If the input starts with "PS1", validate and set a new shell prompt
        valide_(input_string, prompt);      
    }
    else{
        int i=0;
        char* input_cmds[30], temp_input_str[50];   // Array to store the individual commands and arguments, and a temporary string to hold the input for tokenization
        strcpy(temp_input_str, input_string);
        input_cmds[0] = strtok(temp_input_str, " ");
        while(input_cmds[i]){
            input_cmds[++i] = strtok(NULL, " ");
        }
        input_cmds[i] = NULL;   
        int argc = i;
        i=0;
        int cmd_type = check_command_type(input_cmds[0]);   // Check the type of the command (built-in, external, or invalid) using the check_command_type function
        if(cmd_type==BUILTIN){
            execute_internal_commands(input_cmds, argc, input_string);  // Execute the built-in command with the provided arguments and input string
        }       
        else if(cmd_type==EXTERNAL){
            execute_external_commands(input_cmds, argc);    // Execute the external command with the provided arguments
        }  
        else{
            printf("Invalid Command\n");
            return;
        }      
    }

}

void extract_external_commands(char** arr){     // Function to extract external commands from a file and store them in an array for later use
    int fd, i=0, j=0;
    char ch, str[20];
    if((fd = open("external_cmd.txt", O_RDONLY))==-1){
        perror("ERROR:");
        exit(0);
    }
    while(i<152){
        while(read(fd, &ch, sizeof(char))!=0 && ch!='\n') str[j++] = ch;
        str[j] = '\0';
        arr[i] = malloc((j+1)*sizeof(char));
        strcpy(arr[i], str);
        i++;j=0;
    }
}

void insert_info(int pid, char* input_string, proc_list** head){    // Function to insert information about a stopped background process into a linked list for tracking
    proc_list* new = malloc(sizeof(proc_list));
    strcpy(new->cmd, input_string);
    new->pid = pid;
    new->link = NULL;
    printf("^Z\n");
    print_list(new);
    new->link = *head;
    *head = new;
    return;
}


int main(){     
    struct sigaction sa={0};    // Declare a sigaction structure to handle signals
    sa.sa_handler = signal_handlr;  // Set the signal handler function to handle SIGINT and SIGTSTP signals
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);   // Register the signal handler for SIGINT (Ctrl+C) to allow the shell to handle interrupt signals gracefully
    sigaction(SIGTSTP, &sa, NULL);  // Register the signal handler for SIGTSTP (Ctrl+Z) to allow the shell to handle stop signals gracefully
    signal(SIGTSTP, SIG_IGN);
    system("clear");
    extract_external_commands(externals);   // Extract external commands from a file and store them in the externals array for later use
    struct termios term;    // Declare a termios structure to modify terminal attributes, specifically to disable the echoing of control characters like Ctrl+C and Ctrl+Z
    tcgetattr(0, &term);    // Get the current terminal attributes for standard input (file descriptor 0)
    term.c_lflag &= ~ECHOCTL;   // Disable the echoing of control characters in the terminal, so that pressing Ctrl+C or Ctrl+Z does not display "^C" or "^Z" in the terminal
    tcsetattr(0, TCSANOW, &term);   //
    while(1){
        bg_flg=0;
        fflush(stdin);   // Flush the standard input buffer to ensure that any pending input is cleared before reading new input
        pid=0;
        input_string[0]='\0';
        printf("%s", prompt);
        if(fgets(input_string, 50, stdin)==NULL){   // Read user input from standard input (stdin) into the input_string buffer, and check for end-of-file (EOF) or error conditions
            if(feof(stdin)){ printf("\n"); exit(0); }   
            clearerr(stdin); 
            input_string[0]='\0'; 
            continue;
        }
        input_string[strcspn(input_string, "\n")] = '\0'; // Remove the trailing newline character from the input string, if present, to prepare it for processing
        __fpurge(stdin);
        if(!strcmp(input_string, "clear")) system("clear"); 
        else scan_input(prompt, input_string);      // Call the scan_input function to process the user input, determine the command type, and execute the appropriate built-in or external command
    } 
}

#endif

