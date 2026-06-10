#include "cmd.h"
#include "../globals/global.h"
#include "../libs/log/log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int is_command_complate(const char *s)
{
    int sq = 0; // '
    int dq = 0; // "

    for (int i = 0; s[i]; ++i)
    {
        if (s[i] == '\\' && s[i + 1])
        {
            ++i;
            continue;
        }

        if (s[i] == '\'' && !dq)
            sq = !sq;
        else if (s[i] == '"' && !sq)
            dq = !dq;
    }

    return (sq == 0 && dq == 0);
}

char *sw_get_line(sw_shell_t *shell)
{
    ssize_t buffsize = SW_START_LINE_BUFF;
    int pos = 0;
    char *buff = malloc(buffsize);
    int c;

    if (!buff)
    {
        errf("Allocation Error\n");
        exit(-1);
    }

    while (1)
    {
        c = getchar();

        if (c == EOF && pos == 0)
        {
            free(buff);
            return NULL;
        }

        if (c == EOF || c == '\n')
            break;

        buff[pos++] = (char)c;

        if (pos >= buffsize)
        {
            buffsize += SW_INC_LINE_BUF;
            buff = realloc(buff, buffsize);
            if (!buff)
            {
                errf("realloc error\n");
                exit(-1);
            }
        }
    }

    buff[pos] = '\0';
    return buff;
}

char *sw_get_command(sw_shell_t *shell)
{
    size_t total_len = 0;
    char *full = calloc(1, 1);

    for (; 1;)
    {
        char *next = sw_get_line(shell);
        if (!next)
            break;

        size_t len = strlen(next);

        full = realloc(full, total_len + len + 2);

        memcpy(full + total_len, next, len);
        total_len += len;

        full[total_len++] = '\n';
        full[total_len] = '\0';

        int cont = (len > 0 && next[len - 1] == '\\');

        free(next);

        if (cont)
        {
            full[total_len - 2] = '\0';
            total_len -= 2;
            continue;
        }

        if (is_command_complate(full))
            break;
    }

    return full;
}
