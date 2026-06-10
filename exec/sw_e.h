#ifndef SW_E_H
#define SW_E_H

#include "../globals/global.h"

typedef struct sw_result {
    int should_exit;
    int status;
} sw_result_t;

sw_result_t sw_execute(sw_shell_t *shell, char **args);
sw_result_t sw_launch(sw_shell_t *shell, char **args);

#endif
