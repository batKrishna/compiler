#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include<stdlib.h>

#define MAX_TOKEN_LEN 100

// --- Keywords ---
const char* keywords[] = {
    "int", "return", "if", "else", "while", "for", 
    "void", "char", "float", "double"
};
const int keywordCount = sizeof(keywords) / sizeof(keywords[0]);

int isKeyword(const char* str) {
    for (int i = 0; i < keywordCount; i++) {
        if (strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

// --- Operators & Symbols ---
int isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || 
            c == '=' || c == '<' || c == '>' || c == '!');
}

int isSpecialSymbol(char c) {
    return (c == ';' || c == ',' || c == '(' || c == ')' ||
            c == '{' || c == '}');
}

// --- Tokenizer ---
void tokenize(FILE* fp) {
    char c;
    char token[MAX_TOKEN_LEN];
    int i = 0;

    while ((c = fgetc(fp)) != EOF) {

        if (isspace(c))
            continue;

        // --- Comments ---
        if (c == '/') {
            char next = fgetc(fp);

            if (next == '/') {
                // Single-line comment
                i = 0;
                token[i++] = '/';
                token[i++] = '/';
                while ((c = fgetc(fp)) != EOF && c != '\n') {
                    if (i < MAX_TOKEN_LEN - 1)
                        token[i++] = c;
                }
                token[i] = '\0';
                printf("Comment (Single-line)\t%s\n", token);
                continue;
            } 
            else if (next == '*') {
                // Multi-line comment
                i = 0;
                token[i++] = '/';
                token[i++] = '*';
                char prev = 0;
                while ((c = fgetc(fp)) != EOF) {
                    if (i < MAX_TOKEN_LEN - 1)
                        token[i++] = c;
                    if (prev == '*' && c == '/')
                        break;
                    prev = c;
                }
                token[i] = '\0';
                printf("Comment (Multi-line)\t%s\n", token);
                continue;
            } 
            else {
                // Just division operator
                if (next != EOF) ungetc(next, fp);
                printf("Operator\t/\n");
                continue;
            }
        }

        // --- Identifiers & Keywords ---
        if (isalpha(c) || c == '_') {
            i = 0;
            token[i++] = c;

            while ((c = fgetc(fp)) != EOF && (isalnum(c) || c == '_')) {
                if (i < MAX_TOKEN_LEN - 1)
                    token[i++] = c;
            }
            token[i] = '\0';

            if (c != EOF && !(isalnum(c) || c == '_'))
                ungetc(c, fp);

            if (isKeyword(token))
                printf("Keyword\t\t%s\n", token);
            else
                printf("Identifier\t%s\n", token);
        }

        // --- Numbers ---
        else if (isdigit(c)) {
            i = 0;
            token[i++] = c;

            while ((c = fgetc(fp)) != EOF && isdigit(c)) {
                if (i < MAX_TOKEN_LEN - 1)
                    token[i++] = c;
            }
            token[i] = '\0';

            if (c != EOF && !isdigit(c))
                ungetc(c, fp);

            printf("Number\t\t%s\n", token);
        }

        // --- Operators & Special Symbols ---
        else {
            if (isOperator(c))
                printf("Operator\t%c\n", c);
            else if (isSpecialSymbol(c))
                printf("Special Symbol\t%c\n", c);
            else
                printf("Unknown\t\t%c\n", c);
        }
    }
}

// --- Main ---
int main(int argc, char* argv[]) {

    #include <stdio.h>
#include <stdlib.h>


     system("tput setaf 2"); // green
    printf("user@RBPROJECTLAB");
    system("tput sgr0");    // reset
    printf(":");
    system("tput setaf 4"); // blue
    printf("~csa48");
    system("tput sgr0");    // reset
    printf("$ ./a.out\n");

   


    if (argc < 2) {
        printf("Usage: %s <source-code-file>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (!fp) {
        perror("File opening failed");
        return 1;
    }

    tokenize(fp);

    fclose(fp);
     system("tput setaf 2"); // green
    printf("user@RBPROJECTLAB");
    system("tput sgr0");    // reset
    printf(":");
    system("tput setaf 4"); // blue
    printf("~csa48");
    system("tput sgr0");    // reset
    printf("$ \n");
    return 0;
}
