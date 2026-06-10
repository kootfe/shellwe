#include "cmd/cmd.h"
#include "config/config.h" 
#include "exec/sw_e.h"
#include "globals/global.h"
#include "libs/log/log.h"
#include "prompt/prompt.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SW_TOK_BUFSIZE 64
#define SW_TOK_BUFSIZE_INC 32
#define SW_TOK_DELIM " \t\r\n\a"
char **sw_split_line(char *line)
{
    int bufsize = SW_TOK_BUFSIZE;
    int pos = 0;
    char **tokens = malloc(bufsize * sizeof(char *));
    char *token;

    if (!tokens)
    {
        errf("Shell We: Allocation error\n");
        exit(-1);
    }

    token = strtok(line, SW_TOK_DELIM);
    for (; token != NULL;)
    {
        tokens[pos++] = token;

        if (pos >= bufsize)
        {
            bufsize += SW_TOK_BUFSIZE_INC;
            tokens = realloc(tokens, bufsize * sizeof(char *));
            if (!tokens)
            {
                exit(-1);
            }
        }
        token = strtok(NULL, SW_TOK_DELIM);
    }
    tokens[pos] = NULL;
    return tokens;
}

void sw_loop(sw_shell_t *shell)
{
    char *line;
    char **args;
    sw_result_t res = {0};

    do
    {
        char *p = parse_prompt(shell);
        printf("%s", p);
        free(p);
        fflush(stdout);
        line = sw_get_command(shell);
        args = sw_split_line(line);
        res = sw_execute(shell, args);
        shell->last_status = res.status; // For the sake of god, DO NOT set this anywhere else,
                                         // i dont want work with desync ._.
        free(line);
        free(args);
    } while (!res.should_exit);
}

int main(int argc, char **argv)
{
    kl_logger_t *logger = kl_logger_init_heap(stdout, OFF);
    kl_set_def_logger(logger);
    sucf("Logger ready!\n");
    sw_shell_t *shell = init_shell("{pwd} >");
    if (!shell)
    {
        errf("Error at shell initilization!\n");
        return -1;
    }
    load_swrc(shell);
    sw_loop(shell);
    free_shell(shell);
    kl_logger_destroy(logger);
    return 0;
}
