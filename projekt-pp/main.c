#include <stdio.h>
#include "config.h"
#include "simulation.h"
#include "ui.h"

#define UI_IDLE_DELAY_MS  50   /* przerwa w petli, zeby nie obciazac procesora, w ms */
#define KEY_QUIT          'q'  /* klawisz konczacy program */

int main(void) {
	Config cfg;
	Simulation sim;
	Ui* ui;
	int key = 0;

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

	ui_draw(ui, &sim, 0);

	while (key != KEY_QUIT) {
		key = ui_read_key(ui);
		if (key == 'r') {
			ui_window_resize(ui);
		}
		ui_draw(ui, &sim, 0);
		ui_sleep(UI_IDLE_DELAY_MS);
	}

	ui_destroy(ui);

	return 0;
}