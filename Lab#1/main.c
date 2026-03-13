#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char ch;
    struct Node *next;
} Node;

Node *create_node(char ch) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->ch = ch;
    new_node->next = NULL;
    return new_node;
}

void append_node(Node **head, Node **tail, char ch) {
    Node *new_node = create_node(ch);
    if (new_node == NULL) return;
    
    if (*head == NULL) {
        *head = new_node;
        *tail = new_node;
    } else {
        (*tail)->next = new_node;
        *tail = new_node;
    }
}

void print_list(Node *head) {
    Node *curr = head;
    int first = 1;
    int count = 0;
    
    while (curr != NULL) {
        if (!first) {
            printf(", ");
        }
        
     
        if (count % 10 == 0 && count != 0) {
            printf("\n");
        }
    
        switch (curr->ch) {
            case '\n':
                printf("'\\n'");
                break;
            case '\t':
                printf("'\\t'");
                break;
            case ' ':
                printf("' '");
                break;
            case '\\':
                printf("'\\\\'");
                break;
            case '\'':
                printf("'\\''");
                break;
            default:
                printf("'%c'", curr->ch);
        }
        
        first = 0;
        curr = curr->next;
        count++;
    }
    printf("\n");
}

void free_list(Node *head) {
    Node *curr = head;
    while (curr != NULL) {
        Node *temp = curr;
        curr = curr->next;
        free(temp);
    }
}

int main(void) {
    FILE *fp;
    int c;
    Node *head = NULL;
    Node *tail = NULL;

    fp = fopen("main.c", "r");
    if (fp == NULL) {
        printf("Can't open main.c \n");
        return 1;
    }


    while ((c = fgetc(fp)) != EOF) {
        append_node(&head, &tail, (char)c);
    }

    fclose(fp);

    print_list(head);


    free_list(head);
    
    return 0;
}
