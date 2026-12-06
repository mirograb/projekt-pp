#ifndef INTERSECTION_H
#define INTERSECTION_H

#include "queue.h"

#define MAX_LANES 4   // maksymalna ilosc pasow
#define MIN_LANES 1   // minimalna ilosc pasow

typedef enum {
    DIR_NORTH = 0,
    DIR_EAST,
    DIR_SOUTH,
    DIR_WEST,
    DIR_COUNT // liczba wlotów (łączna)  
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


typedef enum {
    PHASE_NS = 0,   // zielone dla Północ i Południe
    PHASE_EW,       // zielone dla Wschód i Zachód
    PHASE_COUNT
} Phase;

typedef struct {
    Road roads[DIR_COUNT];
    Phase current_phase;
    int phase_timer;      // aktualny krok fazy 
    int green_time;       // wyrażony w krokach czas jaki kazde zielone ma trwac 
} Intersection;

void lane_init(Lane* lane);
int lane_add_vehicle(Lane* lane, Vehicle v);
int lane_release_vehicle(Lane* lane, int step, Vehicle* out);
int road_init(Road* road, Direction dir, int lane_count);
int road_choose_lane(const Road* road);

int intersection_init(Intersection* x, const int lane_counts[DIR_COUNT], int green_time);
int intersection_is_green(const Intersection* x, Direction dir);
void intersection_update_lights(Intersection* x);

const char* direction_name(Direction dir);
const char* phase_name(Phase phase);
int parse_direction(char c, Direction* out);
#endif