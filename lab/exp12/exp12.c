// EXP 12: CODE GENERATION (TAC → 8086 Assembly)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is a number
int isnum(const char *s) {
    if (*s == '-' || *s == '+')
        s++;
    if (!*s) return 0;
    while (*s)
        if (!isdigit(*s++)) return 0;
    return 1;
}

int main(int argc, char *argv[]) {
    FILE *in = stdin;
    if (argc > 1)
        in = fopen(argv[1], "r");
    if (!in) {
        perror("open");
        return 1;
    }

    // Assembly header
    printf("; Simple TAC -> 8086 (MASM/TASM style)\n");
    printf(".stack 100h\n.data\n");
    printf("a dw 0\nb dw 0\nc dw 0\nd dw 0\nt1 dw 0\nt2 dw 0\n\n");
    printf(".code\nstart:\n");
    printf(" mov ax,@data\n mov ds,ax\n");

    char line[128], left[32], right1[32], right2[32], op;

    // Read each line of TAC
    while (fgets(line, sizeof(line), in)) {

        // Case 1: Arithmetic operations like a = b + c
        if (sscanf(line, "%s = %s %c %s", left, right1, &op, right2) == 4) {
            printf(" mov ax,%s\n", right1);
            if (op == '+') printf(" add ax,%s\n", right2);
            if (op == '-') printf(" sub ax,%s\n", right2);
            if (op == '*') {
                printf(" mov bx,%s\n", right2);
                printf(" imul bx\n");
            }
            if (op == '/') {
                printf(" cwd\n");
                printf(" mov bx,%s\n", right2);
                printf(" idiv bx\n");
            }
            printf(" mov %s,ax\n", left);
        }

        // Case 2: Simple assignment (e.g. a = b or a = 5)
        else if (sscanf(line, "%s = %s", left, right1) == 2) {
            if (isnum(right1))
                printf(" mov %s,%s\n", left, right1);
            else {
                printf(" mov ax,%s\n", right1);
                printf(" mov %s,ax\n", left);
            }
        }

        // Case 3: Conditional jump (e.g. if a > b goto L1)
        else if (strncmp(line, "if", 2) == 0) {
            sscanf(line, "if %s > %s goto %s", right1, right2, left);
            printf(" mov ax,%s\n", right1);
            printf(" cmp ax,%s\n", right2);
            printf(" jg %s\n", left);
        }

        // Case 4: Unconditional jump (e.g. goto L1)
        else if (strncmp(line, "goto", 4) == 0) {
            sscanf(line, "goto %s", left);
            printf(" jmp %s\n", left);
        }

        // Case 5: Label (e.g. L1:)
        else if (strchr(line, ':')) {
            printf("%s", line);
        }
    }

    // Assembly footer
    printf(" mov ax,4C00h\n int 21h\nend start\n");

    if (in != stdin)
        fclose(in);

    return 0;
}
