#ifndef INTERSECTION_H
#define INTERSECTION_H

#include "queue.h"

#define MAX_LANES 3   

typedef enum {
    DIR_NORTH = 0,
    DIR_EAST,
    DIR_SOUTH,
    DIR_WEST,
    DIR_COUNT         
} Direction;

typedef struct {
    Queue queue;     
    int max_queue_len; 
    int served;        
    int rejected;      
    long total_wait;  
} Lane;

typedef struct {
    Direction direction;
    int lane_count; 
    Lane lanes[MAX_LANES];
} Road;

void lane_init(Lane* lane);
int  lane_add_vehicle(Lane* lane, Vehicle v);
int  lane_release_vehicle(Lane* lane, int step, Vehicle* out);
int  road_init(Road* road, Direction dir, int lane_count);
int  road_choose_lane(const Road* road);

#endif