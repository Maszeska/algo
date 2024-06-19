#include "linkedList.h"
#include <iostream>

// Constructor
linkedList::linkedList() : head(nullptr) {}

// Destructor
linkedList::~linkedList() {
    clear();
}

// Add an element to the front of the list
void linkedList::addFront(char newValue) {
    Node* newNode = new Node;
    newNode->data = newValue;
    newNode->next = head;
    head = newNode;
}
void linkedList::addFront(int newValue) {
    Node* newNode = new Node;
    newNode->dataI = newValue;
    newNode->data = '\0';
    newNode->next = head;
    head = newNode;
}


int linkedList::popFrontInt() {
    int frontData = '\0'; // Default value if list is empty

    if (head != nullptr) {
        frontData = head->dataI;
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    return frontData;
}

char linkedList::popFront() {
    char frontData = ' '; // Default value if list is empty

    if (head != nullptr) {
        frontData = head->data;
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    return frontData;
}


// Get the data of the front element
char linkedList::getFront() const {
    if (head != nullptr) {
        return head->data;
    } else {
        return '\0'; // Return null character if list is empty
    }
}

int linkedList::getFrontInt() const {
    if (head != nullptr) {
        return head->dataI;
    } else {
        return '\0'; // Return null character if list is empty
    }
}


// Remove the front element
void linkedList::removeFront() {
    if (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

// Clear the list
void linkedList::clear() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

void linkedList::printList() const {
    Node* current = head; // Start from the head node

    // Traverse the list and print each node's data
    while (current != nullptr) {
        if (current->data == '\0') {
            std::cout << (int)current->dataI << " ";
        } else if (current->data == 'F') {
            std::cout << "IF ";
        } else if (current->data == 'I') {
            std::cout << "MIN";
        } else if (current->data == 'A') {
            std::cout << "MAX";
        } else {
            std::cout << current->data << " ";
        }
        current = current->next; // Move to the next node
    }
    std::cout << std::endl;
}

bool linkedList::isEmpty() const {
    return head == nullptr; // If head is null, the list is empty
}