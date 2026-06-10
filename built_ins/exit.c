#include "blt_in.h"
#include "../exec/sw_e.h"
#include "../globals/global.h"

sw_result_t sw_exit(sw_shell_t *shell, char **args)
{
    sw_result_t res = {
        .status = 0,
        .should_exit = 1
    };
    return res;
}
