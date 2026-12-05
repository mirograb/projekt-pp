#include <stdio.h>
#include "log.h"

void log_init(Log* log) {
	log->head = 0;
	log->count = 0;
}

int log_size(const Log* log) {
	return log->count;
}

void log_add(Log* log, const char* text) {
	int index = (log->head + log->count) % LOG_LINES;
	if (log->count < LOG_LINES) {
		log->count++;
	}
	else {
		log->head = (log->head + 1) % LOG_LINES;
	}
	snprintf(log->lines[index], LOG_LINE_LEN, "%s", text);
}

const char* log_get(const Log* log, int i) {
	if (i < 0 || i >= log->count) {
		return NULL;
	}
	return log->lines[(log->head + i) % LOG_LINES];
}