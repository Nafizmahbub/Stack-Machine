
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define STACK_MAX 100
#define TOKEN_MAX 32

typedef struct {
    char data[STACK_MAX][TOKEN_MAX];
    int top; // -1 means empty
} Stack;

void init(Stack *s) { s->top = -1; }
int empty(Stack *s) { return s->top < 0; }
int size(Stack *s)  { return s->top + 1; }

int push(Stack *s, const char *tok) {
    if (s->top >= STACK_MAX - 1) return 0;
    s->top++;
    strncpy(s->data[s->top], tok, TOKEN_MAX - 1);
    s->data[s->top][TOKEN_MAX - 1] = '\0';
    return 1;
}

int pop(Stack *s, char *out) {
    if (empty(s)) return 0;
    strcpy(out, s->data[s->top]);
    s->top--;
    return 1;
}

int is_number_like(const char *t) {
    // supports: 12, 12.3, .5, -3, -3.2
    if (!t || !*t) return 0;
    int i = 0, dot = 0, digit = 0;
    if (t[i] == '-') i++;
    for (; t[i]; i++) {
        if (isdigit((unsigned char)t[i])) digit = 1;
        else if (t[i] == '.' && !dot) dot = 1;
        else return 0;
    }
    return digit;
}

void print_stack(Stack *s) {
    printf("\n--- STACK (bottom -> top) size=%d ---\n", size(s));
    if (empty(s)) {
        printf("[empty]\n");
        return;
    }
    for (int i = 0; i <= s->top; i++) {
        if (i == s->top) printf("#%d: %s  <- TOP\n", i + 1, s->data[i]);
        else             printf("#%d: %s\n", i + 1, s->data[i]);
    }
}

int do_binary_op(Stack *s, char op, char *msg, size_t msgsz) {
    if (size(s) < 2) {
        snprintf(msg, msgsz, "ERROR: Need at least 2 elements in stack!");
        return 0;
    }

    char a[TOKEN_MAX], b[TOKEN_MAX];
    if (!pop(s, a) || !pop(s, b)) {
        snprintf(msg, msgsz, "ERROR: Pop failed.");
        return 0;
    }

    int aNum = is_number_like(a);
    int bNum = is_number_like(b);

    // If any is not numeric, do symbolic result
    if (!aNum || !bNum) {
        char res[2 * TOKEN_MAX + 8];
        snprintf(res, sizeof(res), "(%s%c%s)", b, op, a);
        push(s, res);
        snprintf(msg, msgsz, "TRACE: %s  -> pushed symbolic result %s", (op=='+')?"ADD":(op=='-')?"SUB":(op=='*')?"MUL":"DIV", res);
        return 1;
    }

    double A = atof(a);
    double B = atof(b);
    double R = 0.0;

    if (op == '/' && A == 0.0) {
        // restore
        push(s, b);
        push(s, a);
        snprintf(msg, msgsz, "ERROR: Division by zero! (stack restored)");
        return 0;
    }

    switch (op) {
        case '+': R = B + A; break;
        case '-': R = B - A; break;
        case '*': R = B * A; break;
        case '/': R = B / A; break;
        default:  snprintf(msg, msgsz, "ERROR: Unknown op"); return 0;
    }

    char buf[TOKEN_MAX];
    snprintf(buf, sizeof(buf), "%.2f", R);
    push(s, buf);

    snprintf(msg, msgsz, "TRACE: %s  -> (%s %c %s) = %s (pushed)",
             (op=='+')?"ADD":(op=='-')?"SUB":(op=='*')?"MUL":"DIV",
             b, op, a, buf);
    return 1;
}

void menu() {
    printf("\n========== STACK MACHINE (ISA) ==========\n");
    printf("1) PUSH token (number/word)\n");
    printf("2) POP\n");
    printf("3) ADD   (top two)\n");
    printf("4) SUB   (top two)\n");
    printf("5) MUL   (top two)\n");
    printf("6) DIV   (top two)\n");
    printf("7) PRINT STACK\n");
    printf("0) EXIT\n");
    printf("Select: ");
}

int main() {
    Stack st;
    init(&st);

    while (1) {
        menu();

        int option;
        if (scanf("%d", &option) != 1) {
            // clear bad input
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("ERROR: invalid input.\n");
            continue;
        }

        if (option == 0) {
            printf("HALT. Bye!\n");
            break;
        }

        if (option == 1) {
            char tok[TOKEN_MAX];
            printf("ISA: PUSH <token>\nEnter token: ");
            scanf("%31s", tok);

            if (!push(&st, tok)) {
                printf("ERROR: Stack overflow.\n");
            } else {
                printf("TRACE: PUSH %s (pushed)\n", tok);
            }
            print_stack(&st);
        }
        else if (option == 2) {
            char out[TOKEN_MAX];
            printf("ISA: POP\n");
            if (!pop(&st, out)) {
                printf("ERROR: Stack is empty.\n");
            } else {
                printf("TRACE: POP -> %s\n", out);
            }
            print_stack(&st);
        }
        else if (option == 3 || option == 4 || option == 5 || option == 6) {
            char msg[256];
            char op = (option == 3) ? '+' :
                      (option == 4) ? '-' :
                      (option == 5) ? '*' : '/';

            printf("ISA: %s\n", (op=='+')?"ADD":(op=='-')?"SUB":(op=='*')?"MUL":"DIV");
            do_binary_op(&st, op, msg, sizeof(msg));
            printf("%s\n", msg);
            print_stack(&st);
        }
        else if (option == 7) {
            print_stack(&st);
        }
        else {
            printf("ERROR: invalid option.\n");
        }
    }

    return 0;
}
