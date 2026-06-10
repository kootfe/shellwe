#include "sw_e.h"
#include "../built_ins/blt_in.h"
#include "../globals/global.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

sw_result_t sw_launch(sw_shell_t *shell, char **args)
{
    pid_t pid;
    int status;

    pid = fork();

    if (pid == 0)
    {
        if (execvp(args[0], args) < 0)
        {
            fprintf(stderr, "Shell We: Command not found: \"%s\"!\n", args[0]);
        }
        exit(127);
    }else if (pid < 0)
    {
        perror("sw");
        return (sw_result_t){0, 1};
    }

    waitpid(pid, &status, 0);

    if (WIFEXITED(status))
        return (sw_result_t){0, WEXITSTATUS(status)};

    if (WIFSIGNALED(status))
        return (sw_result_t){0, 128 + WTERMSIG(status)};

    return (sw_result_t){0, 1};
}

sw_result_t sw_execute(sw_shell_t *shell, char **args)
{
    if (!args[0])
        return (sw_result_t){0, 0};

    for (int i = 0; i < sw_num_blt_ins(); i++)
    {
        if (strcmp(args[0], blt_in_str[i]) == 0)
            return blt_in_func[i](shell, args);
    }

    return sw_launch(shell, args);
}
