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
	if (lane_count < 1 || lane_count > MAX_LANES) {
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
