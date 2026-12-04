#include <stdio.h>
#include "config.h"
#include "simulation.h"
#include "ui.h"
#include "scenario.h"
#include "stats.h"

#define UI_IDLE_DELAY_MS  300   //opoznienie miedzy krokami w ms
#define ERR_LEN 128

int main(void) {
	Config cfg;
	Simulation sim;
	Ui* ui;
	Scenario sc;
	int key = 0;
	int paused = 0;
	char err[ERR_LEN];

	config_init_default(&cfg);

	if (!sim_init(&sim, &cfg)) {
		printf("Bledna konfiguracja\n");
		return 1;
	}

	ui = ui_create();
	if (ui == NULL) {
		printf("Nie udalo sie uruchomic interfejsu\n");
		return 1;
	}

	if (!scenario_load(&sc, "scenarios/ok.txt", err, sizeof(err))) {
		printf("Blad scenariusza: %s\n", err);
		ui_destroy(ui);
		return 1;
	}

	ui_draw(ui, &sim, 0);

	while (key != KEYBIND_QUIT && !sim_is_finished(&sim)) {
		key = ui_read_key(ui);
		if (key == KEYBIND_WIN_RESIZE) {	
			ui_window_resize(ui);
		}
		if (key == KEYBIND_PAUSE) {
			paused = !paused;
		}

		if (!paused) {
			scenario_apply(&sc, &sim);
			sim_step(&sim);
			ui_sleep(UI_IDLE_DELAY_MS);
		}
		else {
			if (key == KEYBIND_STEP) {
				scenario_apply(&sc, &sim);
				sim_step(&sim);
			}
		}
		ui_draw(ui, &sim, paused);
		ui_sleep(30);
	}

	ui_destroy(ui);
	stats_print_summary(&sim);

	return 0;
}