#include "../globals/global.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SWRD_PATH "/%s/.swrc"

void load_swrc(sw_shell_t *shell)
{
    char path[256];
    snprintf(path, sizeof(path), SWRD_PATH, getenv("HOME"));

    FILE *f = fopen(path, "r");
    if (!f)
        return;

    char line[1024];

    for (; fgets(line, sizeof(line), f);)
    {
        line[strcspn(line, "\n")] = 0;

        if (strncmp(line, "prompt=", 7) == 0)
        {
            char *p = strdup(line + 7);
            set_prompt(shell, p);
        }
    }

    fclose(f);
}
