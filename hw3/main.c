#include <stdio.h>
#include <string.h>

#define MAX_TOKEN 1000
#define MAX_LEXEME 64

#define TOKEN_NUM 1
#define TOKEN_PLUS 2
#define TOKEN_LPAREN 3
#define TOKEN_RPAREN 4
#define TOKEN_EOF 5
#define TOKEN_ERROR 6

typedef struct Node {
    char lexeme[MAX_LEXEME];
    int token;
    struct Node *next;
} Node;

Node node_pool[MAX_TOKEN];
int node_count = 0;
Node *head = NULL;
Node *tail = NULL;
Node *current = NULL;
int has_error = 0;
int level = 0;

int is_digit(char c) {
    return c >= '0' && c <= '9';
}

int is_space(char c) {
    return c == ' ' || c == '\n' || c == '\t' || c == '\r';
}

void append_token(const char *lexeme, int token) {
    Node *n;

    if (node_count >= MAX_TOKEN) {
        has_error = 1;
        return;
    }

    n = &node_pool[node_count++];
    strcpy(n->lexeme, lexeme);
    n->token = token;
    n->next = NULL;

    if (head == NULL) {
        head = n;
        tail = n;
    } else {
        tail->next = n;
        tail = n;
    }
}

void scanner(FILE *fp) {
    int c;
    char buffer[MAX_LEXEME];
    int i;

    while ((c = fgetc(fp)) != EOF) {
        if (is_space((char)c)) {
            continue;
        }

        if (is_digit((char)c)) {
            i = 0;
            buffer[i++] = (char)c;

            while ((c = fgetc(fp)) != EOF && is_digit((char)c)) {
                if (i < MAX_LEXEME - 1) {
                    buffer[i++] = (char)c;
                }
            }

            buffer[i] = '\0';
            append_token(buffer, TOKEN_NUM);

            if (c != EOF) {
                ungetc(c, fp);
            }
        } else if (c == '+') {
            append_token("+", TOKEN_PLUS);
        } else if (c == '(') {
            append_token("(", TOKEN_LPAREN);
        } else if (c == ')') {
            append_token(")", TOKEN_RPAREN);
        } else {
            buffer[0] = (char)c;
            buffer[1] = '\0';
            append_token(buffer, TOKEN_ERROR);
        }
    }

    append_token("EOF", TOKEN_EOF);
}

void print_indent(void) {
    int i;
    for (i = 0; i < level; i++) {
        printf("  ");
    }
}

void syntax_error(void) {
    print_indent();
    if (current != NULL) {
        printf("syntax error near '%s'\n", current->lexeme);
    } else {
        printf("syntax error\n");
    }
    has_error = 1;
}

int lookahead(void) {
    if (current == NULL) {
        return TOKEN_EOF;
    }
    return current->token;
}

void advance(void) {
    if (current != NULL) {
        current = current->next;
    }
}

void parse_S(void);
void parse_S_prime(void);
void parse_E(void);

void parse_S(void) {
    print_indent();
    printf("S -> E S'\n");

    level++;

    if (lookahead() == TOKEN_NUM || lookahead() == TOKEN_LPAREN) {
        parse_E();
        if (!has_error) {
            parse_S_prime();
        }
    } else {
        syntax_error();
    }

    level--;
}

void parse_S_prime(void) {
    if (lookahead() == TOKEN_PLUS) {
        print_indent();
        printf("S' -> + S\n");
        level++;

        print_indent();
        printf("+\n");
        advance();

        parse_S();
        level--;
    } else if (lookahead() == TOKEN_RPAREN || lookahead() == TOKEN_EOF) {
        print_indent();
        printf("S' -> epsilon\n");
    } else {
        syntax_error();
    }
}

void parse_E(void) {
    if (lookahead() == TOKEN_NUM) {
        print_indent();
        printf("E -> num\n");
        level++;
        print_indent();
        printf("%s\n", current->lexeme);
        advance();
        level--;
    } else if (lookahead() == TOKEN_LPAREN) {
        print_indent();
        printf("E -> ( S )\n");
        level++;

        print_indent();
        printf("(\n");
        advance();

        parse_S();

        if (!has_error && lookahead() == TOKEN_RPAREN) {
            print_indent();
            printf(")\n");
            advance();
        } else if (!has_error) {
            syntax_error();
        }

        level--;
    } else {
        syntax_error();
    }
}

void print_tokens(void) {
    Node *p = head;
    printf("Tokens:\n");
    while (p != NULL) {
        printf("%s", p->lexeme);
        if (p->next != NULL) {
            printf(" -> ");
        }
        p = p->next;
    }
    printf("\n\n");
}

int main(void) {
    FILE *fp;

    fp = fopen("test.c", "r");
    if (fp == NULL) {
        fp = stdin;
    }

    scanner(fp);

    if (fp != stdin) {
        fclose(fp);
    }

    print_tokens();

    current = head;
    parse_S();

    if (!has_error && lookahead() == TOKEN_EOF) {
        printf("\naccept\n");
    } else {
        if (!has_error) {
            syntax_error();
        }
        printf("\nreject\n");
    }

    return 0;
}
