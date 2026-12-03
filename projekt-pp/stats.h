#ifndef STATS_H
#define STATS_H

#include "simulation.h"

int  stats_total_served(const Intersection* x);     // ile aut łącznie przejechało 
int  stats_total_waiting(const Intersection* x);    // ile aut czeka
int  stats_total_rejected(const Intersection* x);   // ile aut odrzucone
int  stats_peak_queue(const Road* road);            // ile 
void stats_print_summary(const Simulation* sim);    // wyswietlanie statystyk na koniec symulacji
int stats_road_waiting(const Road* r);				// ile aut w kolejce na drodze

#endif 