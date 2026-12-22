#ifndef STRUKDAT_PRIORITY_QUEUE_HPP
#define STRUKDAT_PRIORITY_QUEUE_HPP

#include <iostream>
#include "../../magic/header/magic.hpp"

using namespace std;

// Priority Queue untuk MagicSpell
typedef struct ElmPriorityQueue *pqAdr;

struct ElmPriorityQueue {
    MagicSpell info;
    int priority;
    pqAdr next;
};

struct PriorityQueue {
    pqAdr first;
};

void createPriorityQueue(PriorityQueue &Q);
bool isPriorityQueueEmpty(const PriorityQueue &Q);
pqAdr createElmPriorityQueue(const MagicSpell &spell, int priority);
void deallocateElmPriorityQueue(pqAdr &node);
void enqueue(PriorityQueue &Q, const MagicSpell &spell, int priority);
bool dequeue(PriorityQueue &Q, MagicSpell &spell);
void printPriorityQueue(const PriorityQueue &Q);

#endif //STRUKDAT_PRIORITY_QUEUE_HPP
