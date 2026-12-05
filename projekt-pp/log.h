#ifndef LOG_H
#define LOG_H

#define LOG_LINES 16                    // liczba linijek wyswietlanych  
#define LOG_LINE_LEN 38                 // max znakow w linijce

typedef struct {
    char lines[LOG_LINES][LOG_LINE_LEN];
    int head;                           // indeks najstarszego wpisu 
    int count;
}Log;

void log_init(Log* log);
void log_add(Log* log, const char* text);
int log_size(const Log* log);
const char* log_get(const Log* log, int i);

#endif
