#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "command.h"
#include "log.h"
#include "stats.h"
#include "savestate.h"

#define SEPARATOR_S "-------------STATYSTYKI-------------"
#define SEPARATOR_E "------------------------------------"

#define MAX_GREEN_TIME 60   // max czas zielonego
#define MIN_GREEN_TIME 1   // min czas zielonego

#define PATH_LEN 128	//max dlugosc sciezki
#define PATH_FORMAT "%127s"  // limit w sscanf = PATH_LEN - 1
#define ERR_LEN 37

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



static int cmd_green(const char* line, Ui* ui, Simulation* sim, Scenario* sc, Config* cfg) {
	int n;
	Config tmp;
	Simulation fresh;
	char msg[LOG_LINE_LEN];
	if (sscanf(line, "%*s %d", &n) != 1) {
		ui_log(ui, "nie wykryto <t>");
		return 0;
	}


	tmp = *cfg;

	if (!config_set_green(&cfg, n)){
		ui_log(ui, "bledne <t>");
		return 0;
	}

	tmp.green_time = n;
	if (sim_init(&fresh, &tmp) == 0) {
		ui_log(ui, "bledna konfiguracja");
		return 0;
	}

	*cfg = tmp;
	*sim = fresh;
	sc->next = 0;

	snprintf(msg, sizeof(msg), "zielone: %d, reset", n);
	ui_log(ui, msg);

	return 1;
}


static int cmd_lanes(const char* line, Ui* ui, Simulation* sim, Scenario* sc, Config* cfg) {
	Config tmp;
	Simulation fresh;
	int n[DIR_COUNT];
	char msg[LOG_LINE_LEN];

	if (sscanf(line, "%*s %d %d %d %d", &n[DIR_NORTH], &n[DIR_EAST], &n[DIR_SOUTH], &n[DIR_WEST]) != DIR_COUNT) {
		ui_log(ui, "uzycie: lanes N E S W");
		return 0;
	}


	tmp = *cfg;

	if (!config_set_lanes(&tmp, n)) {
		snprintf(msg, sizeof(msg), "wielkosc lini miedzy %d a %d", MIN_LANES, MAX_LANES);
		ui_log(ui, msg);
		return 0;
	}
	if (sim_init(&fresh, &tmp) == 0) {
		ui_log(ui, "bledna konfiguracja");
		return 0;
	}
	*cfg = tmp;
	*sim = fresh;
	sc->next = 0;

	snprintf(msg, sizeof(msg), "nowe pasy: %d %d %d %d", n[DIR_NORTH], n[DIR_EAST], n[DIR_SOUTH], n[DIR_WEST]);
	ui_log(ui, msg);

	return 1;
}

static int cmd_sc(const char* line, Ui* ui, Simulation* sim, Scenario* sc, Config* cfg) {
	char path[PATH_LEN];
	char err[ERR_LEN];
	char msg[LOG_LINE_LEN];
	Scenario tmp;
	Simulation fresh;
	Config tmpcfg = *cfg;

	if (sscanf(line, "%*s " PATH_FORMAT, path) != 1) {
		ui_log(ui, "uzycie: sc <plik>");
		return 0;
	}

	if (!scenario_load(&tmp, &tmpcfg, path, err, sizeof(err))) {
		ui_log(ui, err);
		return 0;
	}

	if (!sim_init(&fresh, cfg)) {
		ui_log(ui, "blad w inicjalizacji symulacji");
		return 0;
	}
	*sim = fresh;
	*sc = tmp;
	snprintf(msg, sizeof(msg), "scenariusz: %s", path);
	ui_log(ui, msg);
	return 1;

}
//int savestate_save(const Simulation* sim, const char* path, char* err, int err_size) 

static int cmd_save(const char* line, Ui* ui,const Simulation* sim) {
	char path[PATH_LEN];
	char err[ERR_LEN];
	char msg[LOG_LINE_LEN];

	if (sscanf(line, "%*s " PATH_FORMAT, path) != 1) {
		ui_log(ui, "uzycie: save <plik>");
		return 0;
	}

	if (!savestate_save(sim, path, err, ERR_LEN)) {
		ui_log(ui, err);
		return 0;
	}

	snprintf(msg, sizeof(msg), "zapisano jako: %s", path);
	ui_log(ui, msg);
	return 1;
}

static int cmd_load(const char* line, Ui* ui, Simulation* sim, Scenario* sc, Config* cfg) {
	char path[PATH_LEN];
	char err[ERR_LEN];
	char msg[LOG_LINE_LEN];

	if (sscanf(line, "%*s " PATH_FORMAT, path) != 1) {
		ui_log(ui, "uzycie: load <plik>");
		return 0;
	}
	if (!savestate_load(sim,cfg, path, err, ERR_LEN)) {
		ui_log(ui, err);
		return 0;
	}
	sc->count = 0;

	snprintf(msg, sizeof(msg), "wczytano: %s", path);
	ui_log(ui, msg);
	return 1;
}




int command_execute(const char* line, Ui* ui, Simulation* sim, Scenario* sc, Config* cfg) {
	char command[16];
	if (sscanf(line, "%15s", command) == 1) {

		if (strcmp(command, "random") == 0) {
			return 1;
		}
		else if (strcmp(command, "sc") == 0) {
			return cmd_sc(line, ui, sim, sc, cfg);
		}
		else if (strcmp(command, "load") == 0) {
			return cmd_load(line, ui, sim, sc, cfg);
		}
		else if (strcmp(command, "save") == 0) {
			return cmd_save(line, ui, sim);
		}
		else if (strcmp(command, "green") == 0) {
			return cmd_green(line, ui, sim, sc, cfg);
		}
		else if (strcmp(command, "lanes") == 0) {
			return cmd_lanes(line, ui, sim, sc, cfg);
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