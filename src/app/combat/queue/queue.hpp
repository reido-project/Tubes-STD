//
// Created by reido on 12/5/26.
//

#ifndef STRUKDAT_QUEUE_HPP
#define STRUKDAT_QUEUE_HPP

#include <string>

using std::string;

struct ElmQueue;
typedef ElmQueue *address;

struct ElmQueue {
    string info;
    address next;
    address prev;
    const char *sfx; // nullptr = entry tanpa suara
};

struct Queue {
    address first = nullptr;
    address last = nullptr;
};

void enqueue(Queue &Q, const string &info, const char *sfx = nullptr);
string dequeue(Queue &Q);
void printQueue(const Queue &Q, bool delayLast = false, int maxEntries = 0); // 0 = semua

#endif //STRUKDAT_QUEUE_HPP
