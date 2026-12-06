#ifndef CONFIG_H
#define CONFIG_H

#include "intersection.h"

#define DEFAULT_GREEN_TIME     5   // jak dlugo zielone
#define DEFAULT_LANES          2   // ilość pasów
#define DEFAULT_SIM_STEPS     50   // max krokow
#define NO_STEP_LIMIT          0   // ustawienie dla nieksonczonej symki
#define MIN_GREEN_TIME         1   // minimalny czas zielonego
#define MAX_GREEN_TIME        60   // maksymalny czas zielonego
#define PATH_LEN             128   // max dlugosc sciezki
#define PATH_FORMAT      "%127s"   // limit w sscanf = PATH_LEN - 1
#define ERR_LEN               37   // dlugosc bledu (w charach)

//Przyciski: bindy
#define KEYBIND_QUIT          'q'  // wyjscie
#define KEYBIND_WIN_RESIZE    'r'  // resize
#define KEYBIND_PAUSE         'p'  // pauza
#define KEYBIND_STEP          ' '  // krok symulacji - spacja
#define KEYBIND_COMMAND       '/'  // komenda



typedef struct {
    int lane_counts[DIR_COUNT];  
    int green_time;              
    int total_steps;             
} Config;

void config_init_default(Config* cfg);
int config_set_lanes(Config* cfg, const int lanes[DIR_COUNT]);
int config_set_green(Config* cfg, int n);
int config_set_steps(Config* cfg, int n);
#endif 
