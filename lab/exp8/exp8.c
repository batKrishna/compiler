#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

char ip_sym[50];
int ip_ptr = 0;
char op[50], tmp[50];
int n = 0;

// Function declarations
void e();
void e_prime();
void t();
void t_prime();
void f();
void advance();

// Function definitions

void advance() {
    ip_ptr++;
}

void e() {
    strcpy(op, "TE'");
    printf("E = %-25s", op);
    printf("E -> T E'\n");
    t();
    e_prime();
}

void e_prime() {
    int i, l;
    n = 0;

    // Remove 'e' from op
    for (i = 0; i <= strlen(op); i++)
        if (op[i] != 'e')
            tmp[n++] = op[i];
    tmp[n] = '\0';
    strcpy(op, tmp);

    l = strlen(op);
    for (n = 0; n < l && op[n] != 'E'; n++);

    if (ip_sym[ip_ptr] == '+') {
        i = n + 2;
        do {
            op[i + 2] = op[i];
            i++;
        } while (i <= l);

        op[n++] = '+';
        op[n++] = 'T';
        op[n++] = 'E';
        op[n++] = '\'';

        printf("E = %-25s", op);
        printf("E' -> + T E'\n");

        advance();
        t();
        e_prime();
    } else {
        op[n] = 'e';
        for (i = n + 1; i <= strlen(op); i++)
            op[i] = op[i + 1];

        printf("E = %-25s", op);
        printf("E' -> e\n");
    }
}

void t() {
    int i, l;
    n = 0;

    for (i = 0; i <= strlen(op); i++)
        if (op[i] != 'e')
            tmp[n++] = op[i];
    tmp[n] = '\0';
    strcpy(op, tmp);

    l = strlen(op);
    for (n = 0; n < l && op[n] != 'T'; n++);

    i = n + 1;
    do {
        op[i + 2] = op[i];
        i++;
    } while (i < l);

    op[n++] = 'F';
    op[n++] = 'T';
    op[n++] = '\'';

    printf("E = %-25s", op);
    printf("T -> F T'\n");

    f();
    t_prime();
}

void t_prime() {
    int i, l;
    n = 0;

    for (i = 0; i <= strlen(op); i++)
        if (op[i] != 'e')
            tmp[n++] = op[i];
    tmp[n] = '\0';
    strcpy(op, tmp);

    l = strlen(op);
    for (n = 0; n < l && op[n] != 'T'; n++);

    if (ip_sym[ip_ptr] == '*') {
        i = n + 2;
        do {
            op[i + 2] = op[i];
            i++;
        } while (i < l);

        op[n++] = '*';
        op[n++] = 'F';
        op[n++] = 'T';
        op[n++] = '\'';

        printf("E = %-25s", op);
        printf("T' -> * F T'\n");

        advance();
        f();
        t_prime();
    } else {
        op[n] = 'e';
        for (i = n + 1; i <= strlen(op); i++)
            op[i] = op[i + 1];

        printf("E = %-25s", op);
        printf("T' -> e\n");
    }
}

void f() {
    int i, l;
    n = 0;

    for (i = 0; i <= strlen(op); i++)
        if (op[i] != 'e')
            tmp[n++] = op[i];
    tmp[n] = '\0';
    strcpy(op, tmp);

    l = strlen(op);
    for (n = 0; n < l && op[n] != 'F'; n++);

    if (ip_sym[ip_ptr] == 'i' || ip_sym[ip_ptr] == 'I') {
        op[n] = 'i';
        printf("E = %-25s", op);
        printf("F -> i\n");
        advance();
    } else if (ip_sym[ip_ptr] == '(') {
        advance();
        e();
        if (ip_sym[ip_ptr] == ')') {
            advance();

            i = n + 2;
            do {
                op[i + 2] = op[i];
                i++;
            } while (i <= l);

            op[n++] = '(';
            op[n++] = 'E';
            op[n++] = ')';

            printf("E = %-25s", op);
            printf("F -> (E)\n");
        } else {
            printf("\nSyntax error: Missing ')'\n");
            exit(1);
        }
    } else {
        printf("\nSyntax error at '%c'\n", ip_sym[ip_ptr]);
        exit(1);
    }
}

int main() {
    int i;

    printf("\nGrammar without left recursion:\n");
    printf("\tE  -> T E'\n");
    printf("\tE' -> + T E' | e\n");
    printf("\tT  -> F T'\n");
    printf("\tT' -> * F T' | e\n");
    printf("\tF  -> (E) | i\n");

    printf("\nEnter the input expression: ");
    scanf("%s", ip_sym);

    printf("\nExpressions\t\tSequence of Production Rules\n");
    e();

    for (i = 0; i < strlen(ip_sym); i++) {
        if (ip_sym[i] != '+' && ip_sym[i] != '*' &&
            ip_sym[i] != '(' && ip_sym[i] != ')' &&
            ip_sym[i] != 'i' && ip_sym[i] != 'I') {
            printf("\nSyntax error: Invalid symbol '%c'\n", ip_sym[i]);
            break;
        }
    }

    n = 0;
    for (i = 0; i <= strlen(op); i++)
        if (op[i] != 'e')
            tmp[n++] = op[i];
    tmp[n] = '\0';
    strcpy(op, tmp);

    printf("\nE = %-25s\n", op);

    return 0;
}
