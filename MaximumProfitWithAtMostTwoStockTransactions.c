#include <stdio.h>
#include <limits.h>

int max(int a, int b) {

    return (a > b) ? a : b;
}

int maximumProfit(int prices[], int n) {

    if (n == 0) {
        return 0;
    }

    int firstBuy = INT_MIN;
    int firstSell = 0;

    int secondBuy = INT_MIN;
    int secondSell = 0;

    for (int i = 0; i < n; i++) {

        int price = prices[i];

        // Best state after first purchase
        firstBuy =
            max(firstBuy, -price);

        // Best state after first sale
        firstSell =
            max(firstSell,
                firstBuy + price);

        // Best state after second purchase
        secondBuy =
            max(secondBuy,
                firstSell - price);

        // Best state after second sale
        secondSell =
            max(secondSell,
                secondBuy + price);
    }

    return secondSell;
}

int main() {

    int prices[] = {
        3, 3, 5, 0, 0, 3, 1, 4
    };

    int n =
        sizeof(prices) / sizeof(prices[0]);

    int result =
        maximumProfit(prices, n);

    printf("Maximum profit: %d\n", result);

    return 0;
}