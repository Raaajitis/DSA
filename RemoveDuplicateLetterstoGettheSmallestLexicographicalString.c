#include <stdio.h>
#include <string.h>

#define MAX 1000

void removeDuplicateLetters(char str[]) {

    int last[26];
    int used[26] = {0};

    int n = strlen(str);

    // Store last occurrence
    for (int i = 0; i < n; i++) {
        last[str[i] - 'a'] = i;
    }

    char stack[MAX];
    int top = -1;

    for (int i = 0; i < n; i++) {

        char current = str[i];
        int index = current - 'a';

        // Already included
        if (used[index]) {
            continue;
        }

        /*
         * Remove larger characters if
         * they occur again later.
         */
        while (top >= 0 &&
               stack[top] > current &&
               last[stack[top] - 'a'] > i) {

            used[stack[top] - 'a'] = 0;
            top--;
        }

        stack[++top] = current;
        used[index] = 1;
    }

    stack[top + 1] = '\0';

    printf("Smallest unique string: %s\n",
           stack);
}

int main() {

    char str[] = "cbacdcbc";

    removeDuplicateLetters(str);

    return 0;
}