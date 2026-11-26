#ifndef CONFIG_H
#define CONFIG_H

#include "intersection.h";

#define DEFAULT_GREEN_TIME     5   // jak dlugo zielone
#define DEFAULT_LANES          1   // ilość pasów
#define DEFAULT_SIM_STEPS     50   // max krokow
#define NO_STEP_LIMIT          0   // ustawienie dla nieksonczonej symki


typedef struct {
    int lane_counts[DIR_COUNT];  
    int green_time;              
    int total_steps;             
} Config;

void config_init_default(Config* cfg);
#endif 
