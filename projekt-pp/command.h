#ifndef COMMAND_H
#define COMMAND_H
#include "scenario.h"
#include "ui.h"
#include "simulation.h"
#include "scenario.h"
#include "config.h"

int command_execute(const char* line, Ui* ui, Simulation* sim, Scenario* sc, Config* cfg);
#endif 