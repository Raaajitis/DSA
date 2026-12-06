#include <stdio.h>
#include <string.h>

#define MAX 100

int isValidPart(char str[], int start, int length) {

    if (length <= 0 || length > 3) {
        return 0;
    }

    // Leading zero is not allowed
    if (length > 1 && str[start] == '0') {
        return 0;
    }

    int value = 0;

    for (int i = start; i < start + length; i++) {
        value = value * 10 + (str[i] - '0');
    }

    return value <= 255;
}

void restoreIP(char str[],
               int index,
               int part,
               char result[],
               int resultLength) {

    int n = strlen(str);

    // Four parts completed
    if (part == 4) {

        if (index == n) {

            result[resultLength - 1] = '\0';

            printf("%s\n", result);
        }

        return;
    }

    /*
     * Pruning:
     * Remaining characters must fit
     * into the remaining IP sections.
     */
    int remainingChars = n - index;
    int remainingParts = 4 - part;

    if (remainingChars < remainingParts ||
        remainingChars > remainingParts * 3) {

        return;
    }

    // Try parts of length 1, 2 and 3
    for (int length = 1;
         length <= 3 &&
         index + length <= n;
         length++) {

        if (!isValidPart(str, index, length)) {
            continue;
        }

        int oldLength = resultLength;

        // Copy current part
        for (int i = 0; i < length; i++) {

            result[resultLength++] =
                str[index + i];
        }

        // Add separator
        result[resultLength++] = '.';

        restoreIP(
            str,
            index + length,
            part + 1,
            result,
            resultLength
        );

        // Backtrack
        resultLength = oldLength;
    }
}

int main() {

    char str[] = "25525511135";

    char result[MAX];

    printf("Valid IP addresses:\n");

    restoreIP(
        str,
        0,
        0,
        result,
        0
    );

    return 0;
}