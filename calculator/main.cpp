#include <iostream>
#include "linkedList.h"

int main() {
    int numFormulas;
    linkedList mainList, stack, transform, reversedList;
    bool error = false;
    std::cin >> numFormulas;

    // Loop over each formula
    for (int i = 0; i < numFormulas; ++i) {
        char temp = ' ';
        bool isNewNum = true;

        // Loop until a '.' is encountered (input ends)
        while (std::cin >> temp && temp != '.') {
            if (isdigit(temp)) {    // If the character is a digit
                int num = temp - '0';
                if (isNewNum) {     // When there is a new number
                    reversedList.addFront(num);
                    isNewNum = false;
                } else {    // When there is a two or more digits in a number
                    int newNum = reversedList.getFrontInt() * 10 + num;
                    reversedList.removeFront();
                    reversedList.addFront(newNum);
                }
            } else {    // If the character is an operator
                isNewNum = true;
                if (temp == '(' || temp == 'N' || ((temp == '*' || temp == '/') && (stack.getFront() == '+' || stack.getFront() == '-' || stack.getFront() == '\0'))) {
                    // If the operator has higher priority than the operator at the top of the stack
                    stack.addFront(temp);
                } else if (temp == ')') {
                    int number = 1;
                    while (stack.getFront() != '(') {    // Add all elements between '()' from stack to the main list
                        if (stack.getFront() == ',') {
                            number++;        // Counting how many elements are there for MIN and MAX
                            stack.removeFront();
                        } else {
                            reversedList.addFront(stack.popFront());
                        }
                    }
                    stack.removeFront();    // Remove the '(' from the stack
                    if (stack.getFront() == 'F' || stack.getFront() == 'A' || stack.getFront() == 'I' ) {   // If there is IF or MAX or MIN
                        reversedList.addFront(stack.getFront());
                        if (stack.getFront() == 'A' || stack.getFront() == 'I') {
                            reversedList.addFront(number);   // If it's MIN or MAX add number of elements
                        }
                        stack.removeFront();
                    }
                } else if (temp == ',') {      // Adding all elements until '(' or ',' to main list
                    while(stack.getFront() != '(' && stack.getFront() != ',') {
                        reversedList.addFront(stack.popFront());
                    }
                    stack.addFront(temp);   // Add ',' to stack
                } else if (temp == 'I' || temp == 'M') {
                    std::cin >> temp;
                    stack.addFront(temp); // Add 'F' for IF, 'A' for MAX or 'I' for MIN to stack
                    if (temp == 'A' || temp == 'I') {
                        std::cin >> temp;   // Third letter for MIN or MAX
                    }
                } else {
                    // If the operator has lower or the same priority, add operators from the stack to main list until temp has bigger priority
                    while ( stack.getFront() != '\0' && stack.getFront() != '(' && stack.getFront() != ',' &&
                            !(( temp == '*' || temp == '/' ) && (stack.getFront() == '+' || stack.getFront() == '-'))) {
                        reversedList.addFront(stack.popFront());
                    }
                    // Add the current operator to the stack
                    stack.addFront(temp);
                }
            }
        }
        // Append remaining operators from the stack to the mainList
        while (stack.getFront() != '\0') {
            reversedList.addFront(stack.popFront());
        }

        // Reverse the list and save it in mainList
        while (!reversedList.isEmpty()) {
            if (reversedList.getFront() == '\0'){
                mainList.addFront(reversedList.popFrontInt());
            } else {
                mainList.addFront(reversedList.popFront());
            }
        }
        // Print the formula in postfix notation
        mainList.printList();



        int finalResult, n1, n2, n3;
        char oper;
        while ( mainList.getFront() == '\0' ) { // Adding numbers until operator is encountered
            transform.addFront(mainList.popFrontInt());
        }
        oper = mainList.popFront();    // Adding operator to front of transform
        if (oper == 'I' || oper == 'A') {   // If it's MIN or MAX also add number of numbers to compare
            transform.addFront(mainList.popFrontInt());
        }
        transform.addFront(oper);
        transform.printList();

        while ( transform.getFront() != '\0' && !error ) {  // Is running until the lists ends
            oper = transform.popFront();
            n1 = transform.popFrontInt();
            if (oper != 'N') {
                n2 = transform.popFrontInt();
            }
            switch (oper) {
                case '+':
                    finalResult = n2 + n1;
                    break;
                case '-':
                    finalResult = n2 - n1;
                    break;
                case '*':
                    finalResult = n2 * n1;
                    break;
                case 'N':
                    finalResult = -n1;
                    break;
                case 'F':
                    n3 = transform.popFrontInt();
                    finalResult = (n3 > 0) ? n2 : n1;
                    break;
                case 'I': // MIN
                    for (int j = 0; j < n1-1; ++j) {    // n1 here is number of numbers to compare
                        n3 = transform.popFrontInt();
                        n2 = (n2 > n3) ? n3 : n2;
                    }
                    finalResult = n2;
                    break;
                case 'A': // MAX
                    for (int j = 0; j < n1-1; ++j) {
                        n3 = transform.popFrontInt();
                        n2 = (n2 < n3) ? n3 : n2;
                    }
                    finalResult = n2;
                    break;
                case '/':
                    // Check if the divisor is not zero to avoid division by zero error
                    if (n1 != 0) {
                        finalResult = n2 / n1;
                    } else {
                        // Handle division by zero error
                        transform.clear();
                        std::cout << "ERROR" << std::endl;
                        error = true;
                    }
                    break;
            }
            if (!error) {
                transform.addFront(finalResult);
                while ( mainList.getFront() == '\0' && !mainList.isEmpty() ) {
                    transform.addFront(mainList.popFrontInt());
                }
                if (!mainList.isEmpty()) {
                    oper = mainList.popFront();    // Adding operator to front of transform
                    if (oper == 'I' || oper == 'A') {   // Adding number of numbers to compare
                        transform.addFront(mainList.popFrontInt());
                    }
                    transform.addFront(oper);
                }
                transform.printList();
            }
        }
        std::cout << std::endl;

        // Clear lists for the next formula
        mainList.clear();
        stack.clear();
        transform.clear();
        reversedList.clear();
        error = false;
    }
}
