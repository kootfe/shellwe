#include "prompt.h"
#include "../env/env.h"
#include "../globals/global.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *resolve_token(sw_shell_t *shell, const char *t)
{
    if (strcmp(t, "pwd") == 0)
        return get_pwd();
    else if (strcmp(t, "user") == 0)
        return get_user();
    else if (strcmp(t, "status") == 0)
        return get_status(shell);
    else if (strcmp(t, "prompt") == 0)
        return shell->prompt;
    return NULL;
}

/*
 * [pwd] -> current dir
 * [status] -> last exit code
 * [prompt] -> literal prompt sitring
 * [user] -> whoami
 * [host] -> hostname
 */
char *parse_prompt(sw_shell_t *shell)
{
    char *tmpl = shell->prompt;
    size_t len = strlen(tmpl);

    char *out = malloc(sizeof(char) * 2048);
    size_t o = 0;

    for (size_t i = 0; i < len; ++i)
    {
        if (tmpl[i] == '{')
        {
            char key[64];
            size_t k = 0;

            i++;

            for (; i < len && tmpl[i] != '}' && k < sizeof(key) - 1;)
            {
                key[k++] = tmpl[i++];
            }
            key[k] = '\0';
            char *val = resolve_token(shell, key);
            if (!val)
                val = "{?}";

            size_t vlen = strlen(val);
            memcpy(out + o, val, vlen);
            o += vlen;
            continue;
        }
        out[o++] = tmpl[i];
    }

    out[o] = '\0';
    return out;
}
