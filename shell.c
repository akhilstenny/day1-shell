#include <stdio.h>
#include <stdlib.h>
#include<string.h>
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


int main(void) {
    while (1) {
        printf("> ");
        char *line = lsh_read_line();
        char **args = lsh_split_line(line);

        for (int i = 0; args[i] != NULL; i++) {
            printf("args[%d] = [%s]\n", i, args[i]);
        }

        free(args);
        free(line);
    }

    return 0;
}



