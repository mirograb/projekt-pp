#ifndef TRAFFIC_H
#define TRAFFIC_H
#include "simulation.h"

#define MIN_PROB 0		//dolny zakres prawdopodobienstwa
#define MAX_PROB 100	//gorny zakres prawdopodobienstwa

typedef struct {
	int enabled;
	int chances[DIR_COUNT];
}Traffic;

void traffic_init(Traffic* ran);
int traffic_set(Traffic* ran, const int prob[DIR_COUNT], unsigned int seed);
int traffic_apply(const Traffic* ran, Simulation* sim);



#endif
