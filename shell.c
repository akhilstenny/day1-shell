#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#define LSH_TOK_BUFSIZE 64
#define LSH_TOK_DELIM " \t\r\n\a"
char *lsh_read_line(void)
{
    char *line=NULL;
    size_t bufsize=0;

    if(getline(&line,&bufsize,stdin)==-1){
        if(feof(stdin)){
            exit(EXIT_SUCCESS);
        }else{
            perror("readline");
            exit(EXIT_FAILURE);

        }
    }
    return line;
}
char **lsh_split_line(char *line)
{
    int bufsize=LSH_TOK_BUFSIZE,position=0;
    char **tokens=malloc(bufsize*sizeof(char*));
    char *token;

    if(!tokens){
        fprintf(stderr, "allocation error\n");
        exit(EXIT_FAILURE);
    }

    token=strtok(line,LSH_TOK_DELIM);
    while(token!=NULL){
        tokens[position]=token;
        position++;

        if(position>=bufsize){
            bufsize+=LSH_TOK_BUFSIZE;
            tokens=realloc(tokens,bufsize*sizeof(char*));
            if(!tokens){
                fprintf(stderr,"allocation error\n");
                exit(EXIT_FAILURE);
            }
        }

        token=strtok(NULL,LSH_TOK_DELIM);
    }
    tokens[position]=NULL;
    return tokens;
}
int lsh_launch(char **args)
{
    pid_t pid;
    int status;

    pid=fork();
    if(pid==0){
        if(execvp(args[0],args)==-1){
            perror("lsh");
        }
        exit(EXIT_FAILURE);
    }else if(pid<0){
        perror("lsh");
    }else{
        do{
            waitpid(pid,&status,WUNTRACED);
        }while(!WIFEXITED(status) && !WIFSIGNALED(status));
    }
    return 1;
}
int lsh_cd(char **args);
int lsh_help(char **args);
int lsh_exit(char **args);


char *builtin_str[] = {
  "cd",
  "help",
  "exit"
};

int (*builtin_func[]) (char **) = {
  &lsh_cd,
  &lsh_help,
  &lsh_exit
};

int lsh_num_builtins() {
  return sizeof(builtin_str) / sizeof(char *);
}

int lsh_cd(char **args)
{
  if (args[1] == NULL) {
    fprintf(stderr, "lsh: expected argument to \"cd\"\n");
  } else {
    if (chdir(args[1]) != 0) {
      perror("lsh");
    }
  }
  return 1;
}

int lsh_help(char **args)
{
  (void)args;
  int i;
  printf("Stephen Brennan's LSH\n");
  printf("Type program names and arguments, and hit enter.\n");
  printf("The following are built in:\n");

  for (i = 0; i < lsh_num_builtins(); i++) {
    printf("  %s\n", builtin_str[i]);
  }

  printf("Use the man command for information on other programs.\n");
  return 1;
}

int lsh_exit(char **args)
{
  (void)args;
  return 0;
}
int lsh_execute(char **args)
{
  int i;

  if (args[0] == NULL) {
    return 1;
  }

  for (i = 0; i < lsh_num_builtins(); i++) {
    if (strcmp(args[0], builtin_str[i]) == 0) {
      return (*builtin_func[i])(args);
    }
  }

  return lsh_launch(args);
}



void print_prompt(void) {
    char cwd[1024];

    if (getcwd(cwd, sizeof(cwd)) == NULL) {
        printf("> ");
        return;
    }

    const char *home = getenv("HOME");
    if (home != NULL && home[0] != '\0') {
        size_t home_len = strlen(home);
        if (strncmp(cwd, home, home_len) == 0 &&
            (cwd[home_len] == '\0' || cwd[home_len] == '/')) {
            printf("~%s> ", cwd + home_len);
            return;
        }
    }

    printf("%s> ", cwd);
}



int main(void) {
    int status;

    do {
        print_prompt();
        char *line = lsh_read_line();
        char **args = lsh_split_line(line);
        status = lsh_execute(args);

        free(args);
        free(line);
    } while (status);

    return EXIT_SUCCESS;
}


