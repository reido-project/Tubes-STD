//
// Created by reido on 12/5/26.
//

#include "queue.hpp"

#include <iostream>

void enqueue(Queue &Q, const string &info) {
    const auto p = new ElmQueue{info, nullptr, nullptr};

    if (Q.first != nullptr) {
        Q.last->next = p;
        p->prev = Q.last;
        Q.last = p;
    } else {
        Q.first = p;
        Q.last = p;
    }
}

string dequeue(Queue &Q) {
    if (Q.first == nullptr) {
        return "";
    }

    address q = Q.first;
    string info = q->info;

    if (Q.first != Q.last) {
        Q.first = Q.first->next;
        Q.first->prev = nullptr;
    } else {
        Q.first = nullptr;
        Q.last = nullptr;
    }

    delete q;
    return info;
}

void printQueue(const Queue &Q) {
    address q = Q.first;

    while (q != nullptr) {
        cout << q->info << endl;
        q = q->next;
    }
}
