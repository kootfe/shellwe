#include "../exec/sw_e.h"
#include "../globals/global.h"
#include "blt_in.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

sw_result_t sw_cd(sw_shell_t *shell, char **args)
{
    int status = 0;
    int should_exit = 0;

    if (args[1] == NULL)
    {
        chdir(getenv("HOME"));
        status = 0;
        should_exit = 0;
    }
    else if (chdir(args[1]) != 0)
    {
        perror("cd");
        status = -1;
        should_exit = 0;
    }

    sw_result_t res = {.should_exit = should_exit, .status = status};
    return res;
}
