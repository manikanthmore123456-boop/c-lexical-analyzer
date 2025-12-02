#include "header.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

static const char *keywords[] = {
    "auto","break","case","char","const","continue","default","do","double","else","enum",
    "extern","float","for","goto","if","int","long","register","return","short","signed",
    "sizeof","static","struct","switch","typedef","union","unsigned","void","volatile","while"
};

int isKeyword(const char *buffer) {
    int n = sizeof(keywords)/sizeof(keywords[0]);
    for (int i = 0; i < n; i++)
        if (!strcmp(buffer, keywords[i]))
            return 1;
    return 0;
}

int isOperator(int ch) {
    return strchr("+-*/%=><!&|", ch) != NULL;
}

int isSymbol(int ch) {
    return strchr(";:,.(){}[]", ch) != NULL;
}

/* ----------- IDENTIFIER / KEYWORD ----------- */
void processIdentifier(FILE *fp, int *line) {
    char buffer[256];
    int i = 0, ch;

    do {
        buffer[i++] = ch = fgetc(fp);
    } while (isalnum(ch) || ch == '_');

    /* terminate: last read char is non-identifier, so place '\0' at i-1 */
    buffer[i - 1] = '\0';
    if (ch != EOF) 
        ungetc(ch, fp);

    if (isKeyword(buffer))
        printf("Keyword\t\t: %s\n", buffer);
    else
        printf("Identifier\t: %s\n", buffer);
}

/* ----------- STRING LITERAL ----------- */
void processString(FILE *fp, int *line) {
    char buffer[256];
    int i = 0, ch, prev = 0;
    buffer[i++] = '"';

    while ((ch = fgetc(fp)) != EOF) {
        buffer[i++] = ch;
        if (ch == '\n') 
            (*line)++;
        if (ch == '"' && prev != '\\') 
            break;
        prev = ch;
        if (i >= 255) 
            break;
    }
    buffer[i] = '\0';

    if (i > 0 && buffer[i - 1] == '"')
        printf("String Literal\t: %s\n", buffer);
    else
        printf("Error (Line %d)\t: Unclosed string literal\n", *line);
}

/* ----------- CHAR LITERAL ----------- */
void processCharLiteral(FILE *fp, int *line, int startChar) {
    char buffer[256];
    int i = 0;
    int c1, closing;

    /* preserve starting quote (should be '\'' when called) */
    buffer[i++] = (char)startChar;

    c1 = fgetc(fp);
    if (c1 == EOF) { 
        printf("Error (Line %d)\t: Invalid character literal\n", *line); 
        return; 
    }

    buffer[i++] = (char)c1;

    if (c1 == '\\') {
        int esc = fgetc(fp);
        if (esc == EOF) { 
            printf("Error (Line %d)\t: Invalid character literal\n", *line); 
            return; 
        }
        buffer[i++] = (char)esc;
        closing = fgetc(fp);
        if (closing != '\'') {
            printf("Error (Line %d)\t: Invalid character literal\n", *line);
            if (closing != EOF) 
                ungetc(closing, fp);
            return;
        }
        buffer[i++] = (char)closing;
    } 
    else {
        closing = fgetc(fp);
        if (closing != '\'') {
            printf("Error (Line %d)\t: Invalid character literal\n", *line);
            if (closing != EOF) 
                ungetc(closing, fp);
            return;
        }
        buffer[i++] = (char)closing;
    }

    buffer[i] = '\0';
    printf("Character Literal\t: %s\n", buffer);
}

/* ----------- NUMBER HANDLING ----------- */
void processNumber(FILE *fp, int first, int *line) {
    char buffer[256];
    int i = 0;
    int ch;
    int dot = 0;

    buffer[i++] = (char)first;

    /* Look ahead */
    ch = fgetc(fp);

    /* Hex Handling */
    if (first == '0' && (ch == 'x' || ch == 'X')) {
        buffer[i++] = (char)ch;

        while ((ch = fgetc(fp)) != EOF && isxdigit(ch)) 
            buffer[i++] = (char)ch;

        if (isalnum(ch) || ch == '_') {
            while (isalnum(ch) || ch == '_') {
                buffer[i++] = (char)ch;
                ch = fgetc(fp);
            }
            buffer[i] = '\0';
            printf("Error (Line %d)\t: Invalid hexadecimal number %s\n", *line, buffer);
            if (ch != EOF) 
                ungetc(ch, fp);
            return;
        }
        buffer[i] = '\0';
        if (ch != EOF) 
            ungetc(ch, fp);

        printf("Hex Number\t: %s\n", buffer);
        return;
    }

    /* Invalid identifier like 12ab */
    if (isalpha(ch) || ch == '_') {
        buffer[i++] = (char)ch;
        while ((ch = fgetc(fp)) != EOF && (isalnum(ch) || ch == '_'))
            buffer[i++] = (char)ch;

        buffer[i] = '\0';
        printf("Error (Line %d)\t: Invalid identifier '%s' (cannot start with digit)\n", *line, buffer);
        if (ch != EOF) 
            ungetc(ch, fp);
        return;
    }

    /* Put back for further scanning */
    if (ch != EOF) 
        ungetc(ch, fp);

    /* Decimal / float */
    while ((ch = fgetc(fp)) != EOF && (isdigit(ch) || ch == '.')) {
        if (ch == '.') {
            if (dot) {
                buffer[i++] = (char)ch;
                while ((ch = fgetc(fp)) != EOF && (isalnum(ch) || ch == '.'))
                    buffer[i++] = (char)ch;
                buffer[i] = '\0';
                printf("Error (Line %d)\t: Invalid number %s\n", *line, buffer);
                if (ch != EOF)
                    ungetc(ch, fp);
                return;
            }
            dot = 1;
        }
        buffer[i++] = (char)ch;
    }

    /* Check for invalid characters after number: e.g., 10s, 25ab, 3.14kg */
    if (isalpha(ch) || ch == '_') {
        buffer[i++] = (char)ch;
        while ((ch = fgetc(fp)) != EOF && (isalnum(ch) || ch == '_'))
            buffer[i++] = (char)ch;

        buffer[i] = '\0';
        printf("Error (Line %d)\t: Invalid number '%s'\n", *line, buffer);

        if (ch != EOF)
            ungetc(ch, fp);
        return;
    }

    /* Handling valid suffix: f, F, l, L */
    if (strchr("fFlL", ch)) 
        buffer[i++] = (char)ch;
    
    else if (ch != EOF) 
        ungetc(ch, fp);

    buffer[i] = '\0';
    printf("Number\t\t: %s\n", buffer);

}

/* ----------- COMMENTS AND DIVISION OPERATOR ----------- */
void processCommentOrSlash(FILE *fp, int *line, int ch) {
    int next = fgetc(fp);

    if (next == '/') { /* single line */
        while ((ch = fgetc(fp)) != EOF && ch != '\n');
        if (ch == '\n')
            (*line)++;
    }
    else if (next == '*') { /* multi-line */
        int prev = 0;
        while ((ch = fgetc(fp)) != EOF) {
            if (ch == '\n')
                (*line)++;
            if (prev == '*' && ch == '/')
                break;
            prev = ch;
        }
    }
    else {
        if (next != EOF)
            ungetc(next, fp);
        printf("Operator\t: /\n");
    }
}
