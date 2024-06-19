#ifndef ALGOPROJ1_LINKEDLIST_H
#define ALGOPROJ1_LINKEDLIST_H

class linkedList {
private:
    struct Node {
        char data;
        int dataI;
        Node* next;
    };
    Node* head;

public:
    linkedList();
    ~linkedList();

    void addFront(char newValue);
    void addFront(int newValue);
    int popFrontInt();
    char popFront();
    char getFront() const;
    int getFrontInt() const;
    void removeFront();
    void clear();
    void printList() const;
    bool isEmpty() const;

};

#endif //ALGOPROJ1_LINKEDLIST_H



