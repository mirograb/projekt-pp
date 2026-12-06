#ifndef SCENARIO_H
#define SCENARIO_H

#include "simulation.h"
#include "intersection.h"

#define MAX_EVENTS 1000  // maks aut w scenariuszu
#define MAX_LINE_LEN 128 // maksymalna dlugosc linijki w pliku

typedef struct {
    int step;          
    Direction dir;     
} ScenarioEvent;

typedef struct {
    ScenarioEvent events[MAX_EVENTS];
    int count;         
    int next;          
} Scenario;

int scenario_load(Scenario* sc, Config* cfg, const char* path, char* err, int err_size);
void scenario_apply(Scenario* sc, Simulation* sim);



#endif