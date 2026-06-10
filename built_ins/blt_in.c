#include "blt_in.h"

#include "../exec/sw_e.h"
#include "../globals/global.h"

char *blt_in_str[] = {"cd", "exit"};
sw_result_t (*blt_in_func[])(sw_shell_t *, char **) = {&sw_cd, &sw_exit};
int sw_num_blt_ins() { return sizeof(blt_in_str) / sizeof(char *); }
