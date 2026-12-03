#include "simulation.h"

int sim_init(Simulation* sim, const Config* cfg) {
	if (cfg->total_steps < 0) {
		return 0;
	}

	sim->config = *cfg;
	if (!intersection_init(&sim->intersection, cfg->lane_counts, cfg->green_time)) {
		return 0;
	}
	sim->current_step = 0;
	sim->next_vehicle_id = 0;

	return 1;
}

int sim_add_vehicle(Simulation* sim, Direction dir) {
	Road* r;
	Vehicle v;
	int lane;
	int added;

	if (dir < 0 || dir > DIR_COUNT - 1) {
		return 0;
	}

	r = &sim->intersection.roads[dir];

	v.id = sim->next_vehicle_id;
	v.arrival_step = sim->current_step;

	lane = road_choose_lane(r);
	added = lane_add_vehicle(&r->lanes[lane], v);
	sim->next_vehicle_id++;

	return added;
}

void sim_step(Simulation* sim) {
	int i, j;
	Vehicle out;

	for (i = 0; i <= DIR_COUNT - 1; i++)
	{
		Road* road = &sim->intersection.roads[i];

		if (!intersection_is_green(&sim->intersection, (Direction)i)) {
			continue;
		}

		for (j = 0; j < road->lane_count; j++) {
			lane_release_vehicle(&road->lanes[j], sim->current_step, &out);
		}
	}

	intersection_update_lights(&sim->intersection);
	sim->current_step++;
}

int sim_is_finished(const Simulation* sim) {
	if(sim->config.total_steps == NO_STEP_LIMIT || sim->current_step < sim->config.total_steps){
		return 0;
	}
	return 1;
}