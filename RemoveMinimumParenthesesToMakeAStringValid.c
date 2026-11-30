#include <stdio.h>
#include <string.h>

#define MAX 1000

void makeValid(char str[]) {

    int n = strlen(str);

    int stack[MAX];
    int top = -1;

    int remove[MAX] = {0};

    for (int i = 0; i < n; i++) {

        if (str[i] == '(') {

            // Store index of opening bracket
            stack[++top] = i;
        }

        else if (str[i] == ')') {

            if (top >= 0) {

                // Match with an opening bracket
                top--;
            }

            else {

                // Unmatched closing bracket
                remove[i] = 1;
            }
        }
    }

    // Remaining '(' are unmatched
    while (top >= 0) {

        remove[stack[top]] = 1;
        top--;
    }

    char result[MAX];
    int index = 0;

    for (int i = 0; i < n; i++) {

        if (!remove[i]) {
            result[index++] = str[i];
        }
    }

    result[index] = '\0';

    printf("Valid string: %s\n", result);
}

int main() {

    char str[] = "lee(t(c)o)de)";

    makeValid(str);

    return 0;
}