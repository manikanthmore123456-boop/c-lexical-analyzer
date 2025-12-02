#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>

int isKeyword(const char *buffer);
int isOperator(int ch);
int isSymbol(int ch);

void processIdentifier(FILE *fp, int *line);
void processNumber(FILE *fp, int firstChar, int *line);
void processString(FILE *fp, int *line);
void processCharLiteral(FILE *fp, int *line, int startChar);
void processCommentOrSlash(FILE *fp, int *line, int ch);

#endif /* HEADER_H */
