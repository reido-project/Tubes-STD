//
// Created by reido on 12/5/26.
//

#include "queue.hpp"

#include <chrono>
#include <iostream>
#include <thread>
#include <utility>

using std::cout;
using std::endl;
using std::move;
using std::chrono::milliseconds;
using std::this_thread::sleep_for;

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
    string info = move(q->info);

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
    // Cuma 2 log terakhir yang dikasih jeda. Baris kosong (pemisah) gak diitung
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
            sleep_for(milliseconds(750));
        }
        q = q->next;
    }
}
