#include <iostream>
#include <string>
using namespace std;

bool compare(const string& str1, const string& str2) {
    if (str1.length() == str2.length()) {
        return str1 > str2;
    }
    else if (str1.length() > str2.length()) {
        return true;
    }
    else {
        return false; // When str1 < str2
    }
}

void reverse(string& str1, string& str2) {
    string temp;
    temp = str1;

    str1 = str2;
    str2 = temp;
}

int main() {
    int number;
    cin >> number;
    string str;
    string* arr = new string[number];

    for (int i = 0; i < number; ++i) {
        cin >> str;
        arr[i] = str;
    }

    for (int i = 0; i < number - 1; ++i) {
        for (int j = 0; j < number - i - 1; ++j) {
            if (compare(arr[j], arr[j + 1])) {
                reverse(arr[j], arr[j + 1]);
            }
        }
    }

    for (int i = 0; i < number; ++i) {
        cout << arr[i] << endl;
    }

    delete[] arr;
    return 0;
}
