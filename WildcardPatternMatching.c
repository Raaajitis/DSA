#include <stdio.h>
#include <string.h>

#define MAX 100

int wildcardMatch(char text[],
                  char pattern[]) {

    int n = strlen(text);
    int m = strlen(pattern);

    int dp[MAX][MAX] = {0};

    // Empty pattern matches empty text
    dp[0][0] = 1;

    /*
     * An empty text can be matched only
     * by a pattern containing only '*'.
     */
    for (int j = 1; j <= m; j++) {

        if (pattern[j - 1] == '*') {
            dp[0][j] = dp[0][j - 1];
        }
    }

    for (int i = 1; i <= n; i++) {

        for (int j = 1; j <= m; j++) {

            // Exact character or '?'
            if (pattern[j - 1] == '?' ||
                pattern[j - 1] == text[i - 1]) {

                dp[i][j] =
                    dp[i - 1][j - 1];
            }

            // '*' wildcard
            else if (pattern[j - 1] == '*') {

                dp[i][j] =
                    dp[i][j - 1] ||
                    dp[i - 1][j];
            }
        }
    }

    return dp[n][m];
}

int main() {

    char text[] = "adceb";
    char pattern[] = "*a*b";

    if (wildcardMatch(text, pattern)) {

        printf("Pattern matches the text.\n");

    } else {

        printf("Pattern does not match the text.\n");
    }

    return 0;
}