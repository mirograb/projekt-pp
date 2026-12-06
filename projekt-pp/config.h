#ifndef CONFIG_H
#define CONFIG_H

#include "intersection.h";

#define DEFAULT_GREEN_TIME     5   // jak dlugo zielone
#define DEFAULT_LANES          2   // ilość pasów
#define DEFAULT_SIM_STEPS     50   // max krokow
#define NO_STEP_LIMIT          0   // ustawienie dla nieksonczonej symki

//Przyciski: bindy
#define KEYBIND_QUIT          'q'
#define KEYBIND_WIN_RESIZE    'r'
#define KEYBIND_PAUSE         'p'
#define KEYBIND_STEP          ' ' // spacja
#define KEYBIND_COMMAND       '/'



typedef struct {
    int lane_counts[DIR_COUNT];  
    int green_time;              
    int total_steps;             
} Config;

void config_init_default(Config* cfg);
int config_set_lanes(Config* cfg, const int lanes[DIR_COUNT]);
#endif 
