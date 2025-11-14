#include "linkedlist.h"
#include <stdio.h>
#include <stdlib.h>

LinkedList* createList() {
    LinkedList* list = (LinkedList*) malloc(sizeof(LinkedList)); /* create new list */

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;

    return list;
}

void insertFirst(LinkedList* list, void* data) {
    Node* newNode = (Node*) malloc(sizeof(Node)); /* create new node */

    newNode->data = data; /* assign data to node */
    newNode->next = list->head; /* set next pointer of new node to head node*/
    newNode->prev = NULL; /* set the prev pointer of the new node to NULL */

    if (list->head != NULL) { /* if there is a head */
        list->head->prev= newNode; /* set the prev pointer of the old head node to the new node*/
    }
    else {
        list->tail = newNode; /* if empty, node becomes tail */
    }
    
    list->head = newNode; /* the new node becomes the head node */
    list->size++; /* increase list size by 1 */
}

Node* removeFirst(LinkedList* list) {
    Node* temp;

    temp = list->head;
    list->head = list->head->next; /* tail becomes previous of tail */

    if (list->head != NULL) { /* if there is a head, head prev becomes NULL */
        list->head->prev = NULL;
    }
    else {
        list->tail = NULL; /* list is empty */
    }

    list->size--;
    return temp;
}


void insertEnd(LinkedList* list, void* data) {
    Node* newNode = (Node*) malloc(sizeof(Node)); /* create new node */

    newNode->data = data; /* assign data to node */
    newNode->next = NULL;
    newNode->prev = list->tail; /* set the prev pointer of the new node to the tail node */

    if (list->tail != NULL) { /* if there is a tail */
        list->tail->next = newNode; /* set the next pointer of the tail node to the new node*/
    }
    else {
        list->head = newNode; /* if empty, node becomes head */
    }
    
    list->tail = newNode; /* the new node becomes the tail node */
    list->size++; /* increase list size by 1 */
}


Node* removeEnd(LinkedList* list) {
    Node* temp;

    temp = list->tail;
    list->tail = list->tail->prev; /* tail becomes previous of tail */

    if (list->tail != NULL) { /* if there is a tail, tail next becomes NULL */
        list->tail->next = NULL;
    }
    else {
        list->head = NULL; /* list is empty*/
    }

    list->size--;
    return temp;
}


int getSize(LinkedList* list) {
    return list->size;
}


void freeList(LinkedList* list) {
    Node *current, *next;
    current = list->head;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }

    free(list);
}

