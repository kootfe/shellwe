#pragma once

typedef enum ttype{
    T_WORD,
    T_NUMBER,
    T_PIPE,
    T_GT,
    T_GTGT,
    T_LT,
    T_LTLT,
    T_END
} ttype_t;

typedef struct token {
    ttype_t type;
    char *value;
} token_t;

typedef enum lex_state {
    ST_NORMAL,
    ST_IN_SINGLE_QUOTE,
    ST_IN_DOUBLE_QUOTE
} lex_state_t;

token_t *lex(char *line, int *count);
void free_tokens(token_t *tokens, int i);
