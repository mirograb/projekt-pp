#include "intersection.h"

void lane_init(Lane* lane) {
	queue_init(&lane->queue);
	lane->max_queue_len = 0;
	lane->served = 0;
	lane->rejected = 0;
	lane->total_wait = 0;
}

int lane_add_vehicle(Lane* lane, Vehicle v) {
	int added = queue_push(&lane->queue, v);

	if (added) {
		int size = queue_size(&lane->queue);
		if (size > lane->max_queue_len) {
			lane->max_queue_len = size;
		}
	}
	else {
		lane->rejected++;
	}

	return added;
}

int lane_release_vehicle(Lane* lane, int step, Vehicle* out) {
	int released = queue_pop(&lane->queue, out);

	if (released) {
		lane->served++;
		lane->total_wait += step - out->arrival_step;
	}

	return released;
}

int road_init(Road* road, Direction dir, int lane_count) {
	if (lane_count < MIN_LANES || lane_count > MAX_LANES) {
		return 0;
	}

	road->direction = dir;
	road->lane_count = lane_count;

	for (int i = 0; i < lane_count; i++) {
		lane_init(&road->lanes[i]);
	}

	return 1;
}

int road_choose_lane(const Road* road) {
	int best_lane = 0;
	for (int i = 1; i < road->lane_count; i++)
	{
		if (queue_size(&road->lanes[i].queue) < queue_size(&road->lanes[best_lane].queue)) {
			best_lane = i;
		}
	}
	return best_lane;
}

int intersection_init(Intersection* x, const int lane_counts[DIR_COUNT], int green_time) {
	if (green_time < 1) {	// MIN_GREEN_TIME
		return 0;
	}

	for (int i = 0; i < DIR_COUNT; i++) {
		if (!road_init(&x->roads[i], (Direction)i, lane_counts[i])) {
			return 0;
		}
	}

	x->phase_timer = 0;
	x->green_time = green_time;
	x->current_phase = PHASE_NS;

	return 1;
}


// zwraca 1, jesli wlot dir nalezy do aktualnej fazy (ma zielone)
int intersection_is_green(const Intersection* x, Direction dir) {
	if (x->current_phase == PHASE_NS) {
		return dir == DIR_NORTH || dir == DIR_SOUTH;
	}
	return dir == DIR_EAST || dir == DIR_WEST;
}

void intersection_update_lights(Intersection* x) {
	x->phase_timer++;
	if (x->phase_timer >= x->green_time) {
		x->current_phase = (Phase)((x->current_phase +1) % PHASE_COUNT);
		x->phase_timer = 0;

	}
}

const char* direction_name(Direction dir) {
	static const char* DIR_NAMES[DIR_COUNT] = { "N", "E", "S", "W" };

	if (dir < 0 || dir >= DIR_COUNT) {
		return "?";
	}

	return DIR_NAMES[dir];
}



const char* phase_name(Phase phase) {
	static const char* PHASE_NAMES[PHASE_COUNT] = { "NS", "EW" };

	if (phase < 0 || phase >= PHASE_COUNT) {
		return "?";
	}

	return PHASE_NAMES[phase];
}


int parse_direction(char c, Direction* out) {
	static const char DIRECTION_LETTERS[DIR_COUNT] = { 'N', 'E', 'S', 'W' };
	int i;

	for (i = 0; i < DIR_COUNT; i++)
	{
		if (c == DIRECTION_LETTERS[i]) {
			*out = (Direction)i;
			return 1;
		}
	}
	return 0;
}
