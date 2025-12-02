#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "header.h"

int findMain(const char *filename) {

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error");
        return -1;
    }

    char linebuf[1024];
    int found = 0;

    while (fgets(linebuf, sizeof(linebuf), fp)) {
        if (strstr(linebuf, "main(")) {
            found = 1;
            break;
        }
    }
    fclose(fp);
    return found;
}

int main(int argc, char *argv[]) {

    if(argc != 2){
        printf("Usage: %s <input_file.c>\n",argv[0]);
        return 1;
    }

    const char *filename = argv[1];

    int foundMain = findMain(filename);
    if (foundMain == -1) {
        printf("Error: Cannot open file '%s'\n",filename);
        return 1;
    }

    printf("=== Lexical Analysis Output ===\n\n");

    if (!foundMain)
        printf("Error\t\t: main() function not found in source file.\n");

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: Cannot open file.\n");
        return 1;
    }

    int line = 1;
    int ch;

    /* Original arrays from your old code */
    int braceCount = 0, parenCount = 0, bracketCount = 0;
    int braceLine[100], parenLine[100], bracketLine[100];

    while ((ch = fgetc(fp)) != EOF) {

        if (isspace(ch)) {
            if (ch == '\n') 
                line++;
            continue;
        }

        if (ch == '#') {
            while ((ch = fgetc(fp)) != EOF && ch != '\n');
            line++;
            continue;
        }

        if (isalpha(ch) || ch == '_') {
            ungetc(ch, fp);
            processIdentifier(fp, &line);
            continue;
        }

        if (isdigit(ch)) {
            processNumber(fp, ch, &line);
            continue;
        }

        if (ch == '"') { 
            processString(fp, &line); 
            continue; 
        }
        if (ch == '\'') { 
            processCharLiteral(fp, &line, ch); 
            continue; 
        }
        if (ch == '/') { 
            processCommentOrSlash(fp, &line, ch); 
            continue; 
        }

        /* --- ORIGINAL BRACKET LOGIC EXACTLY FROM YOUR OLD CODE --- */

        if (ch == '{') {
            braceCount++;
            if (braceCount < 100) braceLine[braceCount] = line;
            printf("Symbol\t\t: %c\n", ch);
            continue;
        }

        if (ch == '}') {
            if (braceCount == 0)
                printf("Error: Extra closing brace '}' at line %d\n", line);
            else
                braceCount--;
            printf("Symbol\t\t: %c\n", ch);
            continue;
        }

        if (ch == '(') {
            parenCount++;
            if (parenCount < 100) 
                parenLine[parenCount] = line;
            printf("Symbol\t\t: %c\n", ch);
            continue;
        }

        if (ch == ')') {
            if (parenCount == 0)
                printf("Error: Extra closing parenthesis ')' at line %d\n", line);
            else
                parenCount--;
            printf("Symbol\t\t: %c\n", ch);
            continue;
        }

        if (ch == '[') {
            bracketCount++;
            if (bracketCount < 100) 
                bracketLine[bracketCount] = line;
            printf("Symbol\t\t: %c\n", ch);
            continue;
        }

        if (ch == ']') {
            if (bracketCount == 0)
                printf("Error: Extra closing bracket ']' at line %d\n", line);
            else
                bracketCount--;
            printf("Symbol\t\t: %c\n", ch);
            continue;
        }

        /* ---------------------------------------------------------- */

        if (isOperator(ch)) {
            int next = fgetc(fp);
            if (next == '=' || next == ch)
                printf("Operator\t: %c%c\n", ch, next);
            else {
                if (next != EOF) ungetc(next, fp);
                printf("Operator\t: %c\n", ch);
            }
            continue;
        }

        if (isSymbol(ch)) {
            printf("Symbol\t\t: %c\n", ch);
            continue;
        }

        printf("Error (Line %d)\t: Invalid token '%c'\n", line, ch);
    }

    fclose(fp);

    /* ORIGINAL MISSING-BRACKET REPORTING */
    for (int j = 1; j <= braceCount; j++)
        printf("Error: Missing closing brace '}' for opening at line %d\n", braceLine[j]);

    for (int j = 1; j <= parenCount; j++)
        printf("Error: Missing closing parenthesis ')' for opening at line %d\n", parenLine[j]);

    for (int j = 1; j <= bracketCount; j++)
        printf("Error: Missing closing bracket ']' for opening at line %d\n", bracketLine[j]);

    printf("\n=== End of Analysis ===\n");
    return 0;
}
