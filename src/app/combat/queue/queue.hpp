//
// Created by reido on 12/5/26.
//

#ifndef STRUKDAT_QUEUE_HPP
#define STRUKDAT_QUEUE_HPP

#include <string>

using namespace std;

struct ElmQueue;
typedef ElmQueue *address;

struct ElmQueue {
    string info;
    address next;
    address prev;
};

struct Queue {
    address first = nullptr;
    address last = nullptr;
};

void enqueue(Queue &Q, const string &info);
string dequeue(Queue &Q);
void printQueue(const Queue &Q, bool delayLast = false);

#endif //STRUKDAT_QUEUE_HPP
