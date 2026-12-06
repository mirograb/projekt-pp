#ifndef SAVESTATE_H
#define SAVESTATE_H
#include <stdio.h>
#include "simulation.h"
#include "scenario.h"



int savestate_save(const Simulation* sim, const char* path, char* err, int err_size);
int savestate_load(Simulation* sim, Config* cfg, const char* path, char* err, int err_size);
#endif // !SAVESTATE_H
