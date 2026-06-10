#pragma once

#define SW_START_LINE_BUFF 64
#define SW_INC_LINE_BUF SW_START_LINE_BUFF / 2

#include "../globals/global.h"

typedef enum sw_route_style {
    R_PIPE,
    R_DUP,
    R_APPEND,
    R_REDIR,
} sw_route_style_t;

typedef struct sw_route {
    int from_fd;
    int to_fd;
    sw_route_style_t style;
} sw_route_t;

typedef struct sw_command {
    char **argv;
    int argc;
    sw_route_t routes[8];
    int routec;
} sw_command_t;

char *sw_get_command(sw_shell_t *shell);
