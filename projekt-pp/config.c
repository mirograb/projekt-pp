#include "config.h"

void config_init_default(Config* cfg) {
	for (int i = 0; i < DIR_COUNT; i++)
	{
		cfg->lane_counts[i] = DEFAULT_LANES;
	}
	cfg->green_time = DEFAULT_GREEN_TIME;
	cfg->total_steps = DEFAULT_SIM_STEPS; //NO_STEP_LIMIT for inf sim

}
int config_set_lanes(Config* cfg, const int lanes[DIR_COUNT]) {
	int i;
	for (i = 0; i < DIR_COUNT; i++)
	{
		if (lanes[i] > MAX_LANES || lanes[i] < MIN_LANES) {
			return 0;
		}
	}


	for (i = 0; i < DIR_COUNT; i++)
	{
		cfg->lane_counts[i] = lanes[i];
	}

	return 1;
}

int config_set_green(Config* cfg, int n) {

	if (n<MIN_GREEN_TIME || n>MAX_GREEN_TIME) {
		return 0;
	}
	cfg->green_time = n;

	return 1;

}

int config_set_steps(Config* cfg, int n) {
	if (n < 0) {
		return 0;
	}
	cfg->total_steps = n;
	return 1;
}