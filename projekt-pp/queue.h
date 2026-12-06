#ifndef QUEUE_H
#define QUEUE_H

#include "vehicle.h"

#define MAX_QUEUE_LEN 30  // maksymalna dlugosc kolejki

typedef struct {
    Vehicle items[MAX_QUEUE_LEN];
    int head;    // indeks pierwszego pojazdu w kolejce
    int count;   // aktualna liczba pojazdów 
} Queue;

void queue_init(Queue* q);
int  queue_push(Queue* q, Vehicle v);     // 1 = ok, 0 = pełna
int  queue_pop(Queue* q, Vehicle* out);   // 1 = ok, 0 = pusta
int  queue_peek(const Queue* q, Vehicle* out);
int  queue_size(const Queue* q);
int  queue_is_full(const Queue* q);
const Vehicle* queue_get(const Queue* q, int i); //auto z kolejki

#endif