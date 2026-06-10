#ifndef GLOBAL_H
#define GLOBAL_H

typedef struct sw_shell {
    char *prompt;
    int last_status;
    char **env;
    int is_alloc;
} sw_shell_t;

void set_prompt(sw_shell_t *shell, char *prompt);
sw_shell_t *init_shell(char *prompt);
void free_shell(sw_shell_t *shell);

#endif
