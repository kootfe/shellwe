#include "global.h"
#include <stdlib.h>
#include <string.h>

static sw_shell_t *shell = NULL;

sw_shell_t *init_shell(char *prompt)
{
    sw_shell_t *shl = malloc(sizeof(sw_shell_t));
    if (!shl)
        return NULL;

    shl->prompt = strdup(prompt);
    shl->last_status = 0;
    shl->env = NULL;
    return shl;
}

void set_prompt(sw_shell_t *shell, char *prompt)
{
    if (shell->prompt) free(shell->prompt);
    shell->prompt = strdup(prompt);
}

void free_shell(sw_shell_t *shell)
{
    if (!shell) return;
    if (shell->prompt) free(shell->prompt);
    if (shell->env) free(shell->env);
    free(shell);
}
