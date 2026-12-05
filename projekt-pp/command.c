#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "command.h"
#include "log.h"
#include "stats.h"

#define SEPARATOR_S "-------------STATYSTYKI-------------"
#define SEPARATOR_E "------------------------------------"

static void cmd_stats(Ui* ui,const Simulation* sim) {
	int i;
	char line[LOG_LINE_LEN];

	ui_log(ui, SEPARATOR_S);

	snprintf(line, sizeof(line), "Krok: %d", sim->current_step);
	ui_log(ui, line);

	snprintf(line, sizeof(line), "Obsluzone: %d", stats_total_served(&sim->intersection));
	ui_log(ui, line);

	snprintf(line, sizeof(line), "Odrzucone: %d", stats_total_rejected(&sim->intersection));
	ui_log(ui, line);

	for (i = 0; i < DIR_COUNT; i++) {
		const Road* road = &sim->intersection.roads[i];
	
		snprintf(line, sizeof(line), "%s: Obsluzonych %d, rekord %d",
			direction_name((Direction)i),
			stats_road_served(road),
			stats_peak_queue(road));
		ui_log(ui, line);
	}

	snprintf(line, sizeof(line), "Sr. czas oczekiwania: %.1f k", stats_total_avg_wait(&sim->intersection));
	ui_log(ui, line);

	ui_log(ui, SEPARATOR_E);
}



int command_execute(const char* line, Ui* ui, Simulation* sim, Scenario* sc, Config* cfg) {
	char command[16];
	if (sscanf(line, "%15s", command) == 1) {

		if (strcmp(command, "random") == 0) {
			return 1;
		}
		else if (strcmp(command, "sc") == 0) {
			return 1;
		}
		else if (strcmp(command, "green") == 0) {
			return 1;
		}
		else if (strcmp(command, "lanes") == 0) {
			return 1;
		}
		else if (strcmp(command, "stats") == 0) {
			cmd_stats(ui, sim);
			return 1;
		}
		else {
			return 0;
		}
	}
	
	return 0;
}