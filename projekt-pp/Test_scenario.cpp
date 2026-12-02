//#include <stdio.h>
//#include "intersection.h"
//#include "simulation.h"
//#include "config.h"
//#include "scenario.h"
//#include "stats.h"
//#define ERR_LEN 128
//
//void test_scenario(void) {
//	Config cfg;
//	Simulation sim;
//	Scenario sc;
//	char err[ERR_LEN];
//
//	config_init_default(&cfg);
//
//	if (!sim_init(&sim, &cfg)) {
//		printf("Bledna konfiguracja\n");
//		return 1;
//	}
//
//	if (!scenario_load(&sc, "scenarios/ok.txt", err, sizeof(err))) {
//		printf("Blad scenariusza: %s\n", err);
//		return 1;
//	}
//
//	while (sim.current_step < sim.config.total_steps) {
//		scenario_apply(&sc, &sim);
//		sim_step(&sim);
//		stats_print_state(&sim);
//	}
//
//	stats_print_summary(&sim);
//
//}