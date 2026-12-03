#ifndef SIMULATION_H
#define SIMULATION_H

#include "config.h"
#include "intersection.h"

typedef struct {
	Intersection intersection;
	Config config;
	int current_step; //krok symulacji
	int next_vehicle_id; //id dla nastepnego nowego auta
}Simulation;


int sim_init(Simulation* sim, const Config* cfg);
int sim_add_vehicle(Simulation* sim, Direction dir);
void sim_step(Simulation* sim);
int sim_is_finished(const Simulation* sim);
#endif
