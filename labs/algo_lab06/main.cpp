#include <iostream>

void printPalindrome(char* arr, int arraySize, bool isEven) {
    // If the length is odd, add a middle element
    if (!isEven) {
        char evenNum[] = {'0', '2', '4', '6', '8', 'a', 'c'};
        for (char middle : evenNum) {
            // Print the first half of the palindrome
            for (int i = 0; i < arraySize; ++i) {
                std::cout << arr[i];
            }

            // Print the middle element
            std::cout << middle;

            // Print the second half of the palindrome
            for (int i = arraySize - 1; i >= 0; --i) {
                std::cout << arr[i];
            }
            std::cout << std::endl;
        }
    } else {
        // Print the first half of the palindrome
        for (int i = 0; i < arraySize; ++i) {
            std::cout << arr[i];
        }

        // Print the second half of the palindrome
        for (int i = arraySize - 1; i >= 0; --i) {
            std::cout << arr[i];
        }
        std::cout << std::endl;
    }
}

void printCombinations(char* arr, int arraySize, char* numSet, int setSize, bool isEven, int index = 0) {
    // Base case: if index is equal to arraySize, print the palindrome
    if (index == arraySize) {
        printPalindrome(arr, arraySize, isEven);
        return;
    }

    // Recursive case: fill the current index with each character from numSet
    for (int i = 0; i < setSize; ++i) {
        arr[index] = numSet[i];
        printCombinations(arr, arraySize, numSet, setSize, isEven, index + 1);
    }
}

void create(int l) {
    bool isEven = (l % 2 == 0);
    int arraySize = l / 2;
    char* arr = new char[arraySize];

    // Define the sets of characters
    char allNum[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c'};
    int allNumSize = sizeof(allNum) / sizeof(allNum[0]);

    // Print all combinations
    printCombinations(arr, arraySize, allNum, allNumSize, isEven);

    delete[] arr;
}

int main() {
    int l;
    std::cout << "Enter the size of l: ";
    std::cin >> l;

    create(l);

    return 0;
}
