#include <iostream>


int maxProfit(int n, int* P, int* W, int C) {
    int** temp = new int*[n + 1];
    for (int i = 0; i <= n; ++i)
        temp[i] = new int[C + 1];

    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= C; ++j) {
            if (i == 0 || j == 0)
                temp[i][j] = 0;
            else if (W[i - 1] <= j)
                temp[i][j] = fmax(temp[i - 1][j], temp[i - 1][j - W[i - 1]] + P[i - 1]);
            else
                temp[i][j] = temp[i - 1][j];
        }
    }

    int result = temp[n][C];

    for (int i = 0; i <= n; ++i)
        delete[] temp[i];
    delete[] temp;

    return result;
}

int main() {
    int numberOfItems, maxMass;

    while (std::cin >> numberOfItems) {
        int* Payments = new int[numberOfItems];
        int* Weights = new int[numberOfItems];

        for (int i = 0; i < numberOfItems; ++i)
            std::cin >> Payments[i];

        for (int i = 0; i < numberOfItems; ++i)
            std::cin >> Weights[i];

        std::cin >> maxMass;

        int result = maxProfit(numberOfItems, Payments, Weights, maxMass);
        std::cout << result << std::endl;

        delete[] Payments;
        delete[] Weights;
    }
}
