#include <stdio.h>
#include "queue.h"


void queue_init(Queue* q) {
	q->head = 0;
	q->count = 0;
}

int queue_push(Queue* q, Vehicle v) {
	if (q->count == MAX_QUEUE_LEN) {
		return 0;
	}

	q->items[(q->head + q->count) % MAX_QUEUE_LEN] = v;
	q->count++;

	return 1;
}

int  queue_pop(Queue* q, Vehicle* out) {
	if (q->count == 0) {
		return 0;
	}

	*out = q->items[q->head];
	q->head = (q->head + 1) % MAX_QUEUE_LEN;
	q->count--;
	
	return 1;
}

int  queue_peek(const Queue* q, Vehicle* out) {
	if (q->count == 0) {
		return 0;
	}
	*out = q->items[q->head];

	return 1;
}

int queue_size(const Queue* q) {
	return q->count;
}

int queue_is_full(const Queue* q) {
	if (queue_size(q) == MAX_QUEUE_LEN) {
		return 1;
	}
	return 0;
}

const Vehicle* queue_get(const Queue* q, int i) {
	if (i<0 || i>q->count-1) {
		return NULL;
	}
	return &q->items[(q->head + i) % MAX_QUEUE_LEN];
}