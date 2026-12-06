#include <stdio.h>
#include "config.h"
#include "simulation.h"
#include "ui.h"
#include "scenario.h"
#include "stats.h"
#include "log.h"
#include "command.h"
#include "traffic.h"

#define DEFAULT_SCENARIO "scenariaaos/ok.txt"	// sciezka do pliku deafultowego scenariusza
#define UI_IDLE_DELAY_MS  300				// opoznienie miedzy krokami (ms)
#define UI_REFRESH_MS      30				// predkosc odswiezania menu


int main(void) {
	Config cfg;
	Simulation sim;
	Ui* ui;
	Scenario sc;
	Traffic trf;
	int key = 0;
	int paused = 0;
	int running = 1;
	char err[ERR_LEN];
	char cmd[LOG_LINE_LEN];


	config_init_default(&cfg);
	traffic_init(&trf);

	if (!sim_init(&sim, &cfg)) {
		printf("Bledna konfiguracja\n");
		return 1;
	}

	ui = ui_create();
	if (ui == NULL) {
		printf("Nie udalo sie uruchomic interfejsu\n");
		return 1;
	}

	if (!scenario_load(&sc,&cfg, DEFAULT_SCENARIO, err, sizeof(err))) {
		printf("Blad scenariusza: %s\n", err);
		ui_log(ui, "nie udalo sie wczytac scenariusza");
		paused = 1;
	}

	ui_draw(ui, &sim, 0);

	while (running && !sim_is_finished(&sim)) {
		key = ui_read_key(ui);
		if (ui_is_typing(ui)) {
			if (ui_handle_key(ui, key, cmd, sizeof(cmd))) {
				ui_log(ui, cmd);
				command_execute(cmd, ui, &sim, &sc, &cfg, &trf);
			}
		}
		else {
			if (key == KEYBIND_WIN_RESIZE) {
				ui_window_resize(ui);
			}
			if (key == KEYBIND_PAUSE) {
				paused = !paused;
			}
			if (key == KEYBIND_COMMAND) {
				ui_handle_key(ui, key, cmd, sizeof(cmd));
			}
			if (key == KEYBIND_QUIT) {
				running = 0;
			}

			/* krok nie moze sie wykonac w iteracji, w ktorej weszlismy w tryb wpisywania */
			if (!ui_is_typing(ui) && (!paused || key == KEYBIND_STEP)) {
				scenario_apply(&sc, &sim);
				traffic_apply(&trf, &sim);
				sim_step(&sim);
				ui_sleep(UI_IDLE_DELAY_MS);
			}
		}
		ui_draw(ui, &sim, paused);
		ui_sleep(UI_REFRESH_MS);
	}

	ui_destroy(ui);
	stats_print_summary(&sim);

	return 0;
}