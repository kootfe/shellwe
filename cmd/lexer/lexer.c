#include "lexer.h"
#include <stdlib.h>
#include <string.h>

#define TOK_BUF_START 1024
#define TOK_BUF_INC 512
#define WORD_BUF_SIZE 1024

static int ensure_tokens(token_t **tokens, int *cap, int i)
{
    if (i < *cap)
        return 1;

    int new_cap = *cap + TOK_BUF_INC;
    token_t *tmp = realloc(*tokens, sizeof(token_t) * new_cap);
    if (!tmp)
        return 0;

    *tokens = tmp;
    *cap = new_cap;
    return 1;
}

static int flush_word(token_t *tokens, int *i, int *cap, char *buff, int pos)
{
    if (pos <= 0)
        return 1;

    buff[pos] = '\0';

    if (!ensure_tokens(&tokens, cap, *i))
        return 0;

    tokens[*i] = (token_t){T_WORD, strdup(buff)};
    (*i)++;
    return 1;
}

token_t *lex(char *line, int *count)
{
    int cap = TOK_BUF_START;
    token_t *tokens = malloc(sizeof(token_t) * cap);
    if (!tokens)
        return NULL;

    int i = 0;
    int pos = 0;
    char buff[WORD_BUF_SIZE];
    lex_state_t state = ST_NORMAL;

    for (int j = 0; line[j]; ++j)
    {
        char c = line[j];

        if (c == '\'' && state == ST_NORMAL)
        {
            state = ST_IN_SINGLE_QUOTE;
            continue;
        }
        else if (c == '\'' && state == ST_IN_SINGLE_QUOTE)
        {
            state = ST_NORMAL;
            continue;
        }
        else if (c == '"' && state == ST_NORMAL)
        {
            state = ST_IN_DOUBLE_QUOTE;
            continue;
        }
        else if (c == '"' && state == ST_IN_DOUBLE_QUOTE)
        {
            state = ST_NORMAL;
            continue;
        }

        if (state == ST_NORMAL && (c == '|' || c == '>' || c == '<'))
        {
            if (!flush_word(tokens, &i, &cap, buff, pos))
                goto fail;
            pos = 0;

            if (!ensure_tokens(&tokens, &cap, i))
                goto fail;

            if ((c == '>' && line[j + 1] == '>') || (c == '<' && line[j + 1] == '<'))
            {
                tokens[i++] = (token_t){(c == '>') ? T_GTGT : T_LTLT, NULL};
                j++;
            }
            else if (c == '|')
                tokens[i++] = (token_t){T_PIPE, NULL};
            else if (c == '>')
                tokens[i++] = (token_t){T_GT, NULL};
            else if (c == '<')
                tokens[i++] = (token_t){T_LT, NULL};

            continue;
        }

        if (state == ST_NORMAL && (c == ' ' || c == '\t'))
        {
            if (!flush_word(tokens, &i, &cap, buff, pos))
                goto fail;
            pos = 0;
            continue;
        }

        if (pos >= WORD_BUF_SIZE - 1)
        {
            if (!flush_word(tokens, &i, &cap, buff, pos))
                goto fail;
            pos = 0;
        }

        buff[pos++] = c;
    }

    if (!flush_word(tokens, &i, &cap, buff, pos))
        goto fail;

    if (!ensure_tokens(&tokens, &cap, i))
        goto fail;

    tokens[i++] = (token_t){T_END, NULL};

    *count = i;
    return tokens;

fail:
    for (int k = 0; k < i; k++)
    {
        if (tokens[k].value)
            free(tokens[k].value);
    }

    free(tokens);
    *count = 0;
    return NULL;
}

void free_tokens(token_t *tokens, int i)
{
    for (int k = 0; k < i; k++)
    {
        if (tokens[k].value)
            free(tokens[k].value);
    }
    free(tokens);
}
