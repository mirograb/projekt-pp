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