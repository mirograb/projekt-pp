#ifndef COMMAND_H
#define COMMAND_H
#include "scenario.h"
#include "ui.h"
#include "simulation.h"
#include "traffic.h"
#include "config.h"

int command_execute(const char* line, Ui* ui, Simulation* sim, Scenario* sc, Config* cfg, Traffic* trf);
#endif 