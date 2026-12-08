#include <stdio.h>

int main(void) {
    char *line = "ls -l";
    char *args[] = {"ls", "-l", NULL};

    printf("line: %s\n", line);
    printf("line[0]: %c\n", line[0]);
    printf("args[0]: %s\n", args[0]);
    printf("args[0][1]: %c\n", args[0][1]);

    return 0;
}