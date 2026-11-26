#include "config.h"

void config_init_default(Config* cfg) {
	for (int i = 0; i < DIR_COUNT; i++)
	{
		cfg->lane_counts[i] = DEFAULT_LANES;
	}
	cfg->green_time = DEFAULT_GREEN_TIME;
	cfg->total_steps = DEFAULT_SIM_STEPS; //NO_STEP_LIMIT for inf sim

}