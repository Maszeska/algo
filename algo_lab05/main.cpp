#include <iostream>

void takeInput();
void output(bool noClaw);

int main() {
    int nGraphs;
    std::cin >> nGraphs;

    for (int i = 0; i < nGraphs; ++i) {
        takeInput();
    }
    return 0;
}

void takeInput() {
    int size;
    char number;
    bool noClaw = true;
    std::cin >> size;

    char** matrix = new char*[size];
    for (int i = 0; i < size; ++i) {
        matrix[i] = new char[size];
    }

    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            std::cin >> number;
            matrix[i][j] = number;
        }
    }

    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            if (matrix[i][j] == '1') {
                for (int k = j + 1; k < size; ++k) {
                    if (matrix[i][k] == '1') {
                        for (int l = k + 1; l < size; ++l) {
                            if (matrix[i][l] == '1' && matrix[j][k] == '0' && matrix[j][l] == '0' && matrix[k][l] == '0') {
                                noClaw = false;
                                break;
                            }
                        }
                        if (!noClaw)
                            break;
                    }
                }
                if (!noClaw)
                    break;
            }
        }
        if (!noClaw)
            break;
    }

    output(noClaw);

    for (int i = 0; i < size; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

void output(bool noClaw) {
    if (noClaw) {
        std::cout << "1" << std::endl;
    } else {
        std::cout << "0" << std::endl;
    }
}
