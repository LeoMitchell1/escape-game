
#ifndef LINKEDLIST_H
#define LINKEDLIST_H


typedef struct Node {
    void* data;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    int size;
} LinkedList;


LinkedList* createList();
void insertFirst(LinkedList* list, void* data);
Node* removeFirst(LinkedList* list);
void insertEnd(LinkedList* list, void* data);
Node* removeEnd(LinkedList* list);
int getSize(LinkedList* list);
void freeList(LinkedList* list);

#endif