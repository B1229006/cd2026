#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Token types
#define ID_TOKEN 1
#define LITERAL_TOKEN 2
#define TYPE_TOKEN 3
#define MAIN_TOKEN 4
#define IF_TOKEN 5
#define ELSE_TOKEN 6
#define WHILE_TOKEN 7
#define EQUAL_TOKEN 8
#define GREATEREQUAL_TOKEN 9
#define LESSEQUAL_TOKEN 10
#define GREATER_TOKEN 11
#define LESS_TOKEN 12
#define PLUS_TOKEN 13
#define MINUS_TOKEN 14
#define ASSIGN_TOKEN 15
#define LEFTPAREN_TOKEN 16
#define RIGHTPAREN_TOKEN 17
#define LEFTBRACE_TOKEN 18
#define RIGHTBRACE_TOKEN 19
#define SEMICOLON_TOKEN 20

// Keywords
typedef struct {
    char *word;
    int token;
} Keyword;

Keyword keywords[] = {
    {"int", TYPE_TOKEN},
    {"main", MAIN_TOKEN},
    {"if", IF_TOKEN},
    {"else", ELSE_TOKEN},
    {"while", WHILE_TOKEN},
    {NULL, 0}
};

// Check if a string is a keyword
int is_keyword(char *str) {
    for (int i = 0; keywords[i].word != NULL; i++) {
        if (strcmp(str, keywords[i].word) == 0) {
            return keywords[i].token;
        }
    }
    return 0;
}

// Check if a character is a letter (a-z, A-Z, or _)
int is_letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

// Check if a character is a digit (0-9)
int is_digit(char c) {
    return (c >= '0' && c <= '9');
}

// Check if a character is whitespace
int is_whitespace(char c) {
    return c == ' ' || c == '\n' || c == '\t';
}

// Process identifiers and keywords
void process_id_or_keyword(char *lexeme, int len) {
    char token_str[256];
    strncpy(token_str, lexeme, len);
    token_str[len] = '\0';
    
    int token_type = is_keyword(token_str);
    
    if (token_type == TYPE_TOKEN) {
        printf("%s: TYPE_TOKEN\n", token_str);
    } else if (token_type == MAIN_TOKEN) {
        printf("%s: MAIN_TOKEN\n", token_str);
    } else if (token_type == IF_TOKEN) {
        printf("%s: IF_TOKEN\n", token_str);
    } else if (token_type == ELSE_TOKEN) {
        printf("%s: ELSE_TOKEN\n", token_str);
    } else if (token_type == WHILE_TOKEN) {
        printf("%s: WHILE_TOKEN\n", token_str);
    } else {
        printf("%s: ID_TOKEN\n", token_str);
    }
}

// Process number literals
void process_number(char *lexeme, int len) {
    char num_str[256];
    strncpy(num_str, lexeme, len);
    num_str[len] = '\0';
    printf("%s: LITERAL_TOKEN\n", num_str);
}

// Process single character tokens
void process_single_char(char c) {
    switch(c) {
        case '(':
            printf("(: LEFTPAREN_TOKEN\n");
            break;
        case ')':
            printf("): RIGHTPAREN_TOKEN\n");
            break;
        case '{':
            printf("{: LEFTBRACE_TOKEN\n");
            break;
        case '}':
            printf("}: RIGHTBRACE_TOKEN\n");
            break;
        case ';':
            printf(";: SEMICOLON_TOKEN\n");
            break;
        case '+':
            printf("+: PLUS_TOKEN\n");
            break;
        case '-':
            printf("-: MINUS_TOKEN\n");
            break;
        case '=':
            printf("=: ASSIGN_TOKEN\n");
            break;
    }
}

// Extract the content inside main function
void extract_main_content(FILE *fp, char *content, int *size) {
    int c;
    int brace_count = 0;
    int found_main = 0;
    int found_left_brace = 0;
    char buffer[10];
    int buffer_pos = 0;
    
    *size = 0;
    
    while ((c = fgetc(fp)) != EOF) {
        // Look for "main"
        if (!found_main) {
            if (c == 'm') {
                buffer_pos = 0;
                buffer[buffer_pos++] = c;
            } else if (buffer_pos > 0) {
                buffer[buffer_pos++] = c;
                buffer[buffer_pos] = '\0';
                
                if (strcmp(buffer, "main") == 0) {
                    // Check next character is '('
                    int next = fgetc(fp);
                    if (next == '(') {
                        found_main = 1;
                        // Skip until we find '{'
                        while ((c = fgetc(fp)) != EOF) {
                            if (c == '{') {
                                found_left_brace = 1;
                                brace_count = 1;
                                break;
                            }
                        }
                        break;
                    } else {
                        ungetc(next, fp);
                        buffer_pos = 0;
                        buffer[0] = '\0';
                    }
                } else if (buffer_pos >= 4) {
                    // Reset if not matching
                    buffer_pos = 0;
                    buffer[0] = '\0';
                }
            }
        }
    }
    
    // Now extract content inside the braces
    if (found_left_brace) {
        while ((c = fgetc(fp)) != EOF) {
            if (c == '{') {
                brace_count++;
            } else if (c == '}') {
                brace_count--;
                if (brace_count == 0) {
                    break;
                }
            }
            if (brace_count > 0) {
                content[(*size)++] = c;
            }
        }
    }
    content[*size] = '\0';
}

// Scan the content
void scan_content(char *content) {
    int i = 0;
    char lexeme[256];
    int lexeme_len = 0;
    char c;
    
    while (content[i] != '\0') {
        c = content[i];
        
        // Skip whitespace
        if (is_whitespace(c)) {
            i++;
            continue;
        }
        
        // Handle identifiers and keywords
        if (is_letter(c)) {
            lexeme_len = 0;
            lexeme[lexeme_len++] = c;
            i++;
            
            while (content[i] != '\0' && (is_letter(content[i]) || is_digit(content[i]))) {
                lexeme[lexeme_len++] = content[i];
                i++;
            }
            
            process_id_or_keyword(lexeme, lexeme_len);
            continue;
        }
        
        // Handle numbers
        if (is_digit(c)) {
            lexeme_len = 0;
            lexeme[lexeme_len++] = c;
            i++;
            
            while (content[i] != '\0' && is_digit(content[i])) {
                lexeme[lexeme_len++] = content[i];
                i++;
            }
            
            process_number(lexeme, lexeme_len);
            continue;
        }
        
        // Handle two-character operators: ==, >=, <=
        if (c == '=' || c == '>' || c == '<') {
            if (content[i+1] != '\0') {
                if ((c == '=' && content[i+1] == '=') ||
                    (c == '>' && content[i+1] == '=') ||
                    (c == '<' && content[i+1] == '=')) {
                    if (c == '=' && content[i+1] == '=') {
                        printf("==: EQUAL_TOKEN\n");
                    } else if (c == '>' && content[i+1] == '=') {
                        printf(">=: GREATEREQUAL_TOKEN\n");
                    } else if (c == '<' && content[i+1] == '=') {
                        printf("<=: LESSEQUAL_TOKEN\n");
                    }
                    i += 2;
                    continue;
                }
            }
            
            // Single character operators
            if (c == '>') {
                printf(">: GREATER_TOKEN\n");
            } else if (c == '<') {
                printf("<: LESS_TOKEN\n");
            } else if (c == '=') {
                printf("=: ASSIGN_TOKEN\n");
            }
            i++;
            continue;
        }
        
        // Handle single character tokens
        switch(c) {
            case '(':
            case ')':
            case '{':
            case '}':
            case ';':
            case '+':
            case '-':
                process_single_char(c);
                break;
            default:
                break;
        }
        i++;
    }
}

int main(void) {
    FILE *fp;
    char content[10000];
    int content_size;
    
    // Open the current source file
    fp = fopen(__FILE__, "r");
    if (fp == NULL) {
        printf("Cannot open file\n");
        return 1;
    }
    
    // Extract the content inside main function
    extract_main_content(fp, content, &content_size);
    fclose(fp);
    
    // Scan the extracted content
    scan_content(content);
    
    return 0;
}
