#ifndef BLT_IN_H
#define BLT_IN_H

#include "../exec/sw_e.h"
#include "../globals/global.h"

sw_result_t sw_cd(sw_shell_t *shell, char **args);
sw_result_t sw_exit(sw_shell_t *shell, char **args);

extern char *blt_in_str[];
extern sw_result_t (*blt_in_func[])(sw_shell_t *, char **);

int sw_num_blt_ins();

#endif
