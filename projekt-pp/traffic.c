#include<stdlib.h>
#include "traffic.h"


void traffic_init(Traffic* ran) {
	int i;
	ran->enabled = 0;
	for (i = 0; i < DIR_COUNT; i++)
	{
		ran->chances[i] = 0;
	}
}

int traffic_set(Traffic* ran, const int prob[DIR_COUNT], unsigned int seed) {
	int i;
	for (i = 0; i < DIR_COUNT; i++)
	{
		if (prob[i]<MIN_PROB || prob[i]>MAX_PROB) {
			return 0;
		}
	}

	for (i = 0; i < DIR_COUNT; i++)
	{
		ran->chances[i] = prob[i];
	}

	srand(seed);
	ran->enabled = 1;
	return 1;

}

int traffic_apply(const Traffic* ran, Simulation* sim) {
	int i;
	if (!ran->enabled) {
		return 0;
	}
	for (i = 0; i < DIR_COUNT; i++)
	{
		if ((rand() % MAX_PROB) < ran->chances[i]) {
			sim_add_vehicle(sim, (Direction)i);
		}
	}
	return 1;
}