//
// Created by reido on 12/5/26.
//

#include "queue.hpp"

#include <chrono>
#include <iostream>
#include <thread>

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

void printQueue(const Queue &Q, const bool delayLast) {
    // Cari awal dari 2 entry terakhir (baris pemisah gak dihitung)
    address delayFrom = nullptr;
    int found = 0;
    for (address p = Q.last; delayLast && p != nullptr && found < 2; p = p->prev) {
        if (!p->info.empty()) {
            delayFrom = p;
            found++;
        }
    }

    address q = Q.first;
    bool isDelaying = false;

    while (q != nullptr) {
        isDelaying = isDelaying || q == delayFrom;
        cout << q->info << endl;
        if (isDelaying && !q->info.empty()) {
            this_thread::sleep_for(chrono::milliseconds(750));
        }
        q = q->next;
    }
}
