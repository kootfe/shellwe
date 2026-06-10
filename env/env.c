#include "env.h"
#include "../globals/global.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char *get_user() { return getenv("USER") ? getenv("USER") : "unknown"; }
char *get_pwd() {
    static char buf[1024];
    return getcwd(buf, sizeof(buf)) ? buf : "unknown";
}
char *get_status(sw_shell_t *shell)
{
    static char buf[32];
    snprintf(buf, sizeof(buf), "%d", shell->last_status);
    return buf;
}
