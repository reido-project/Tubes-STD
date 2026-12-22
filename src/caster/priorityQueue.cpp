#include "header/priorityQueue.hpp"

void createPriorityQueue(PriorityQueue &Q) {
    Q.first = nullptr;
}

bool isPriorityQueueEmpty(const PriorityQueue &Q) {
    return Q.first == nullptr;
}

pqAdr createElmPriorityQueue(const MagicSpell &spell, const int priority) {
    pqAdr node = new ElmPriorityQueue;
    node->info = spell;
    node->priority = priority;
    node->next = nullptr;
    return node;
}

void deallocateElmPriorityQueue(pqAdr &node) {
    if (node != nullptr) {
        delete node;
        node = nullptr;
    }
}

void enqueue(PriorityQueue &Q, const MagicSpell &spell, const int priority) {
    pqAdr node = createElmPriorityQueue(spell, priority);

    if (Q.first == nullptr || Q.first->priority < priority) {
        node->next = Q.first;
        Q.first = node;
    } else {
        pqAdr current = Q.first;
        while (current->next != nullptr && current->next->priority >= priority) {
            current = current->next;
        }
        node->next = current->next;
        current->next = node;
    }
}

bool dequeue(PriorityQueue &Q, MagicSpell &spell) {
    if (Q.first == nullptr) {
        return false;
    }

    pqAdr node = Q.first;
    spell = node->info;
    Q.first = node->next;
    node->next = nullptr;
    deallocateElmPriorityQueue(node);
    return true;
}

void printPriorityQueue(const PriorityQueue &Q) {
    pqAdr current = Q.first;
    if (current == nullptr) {
        cout << "(Priority Queue kosong)" << endl;
        return;
    }

    uint num = 1;
    while (current != nullptr) {
        cout << num << ". " << current->info.name << " [Priority: " << current->priority
             << ", Min Prof: " << current->info.proficiency << ", Cost: " << current->info.cost
             << ", ATK: " << current->info.atk << "]" << endl;
        current = current->next;
        num++;
    }
}
