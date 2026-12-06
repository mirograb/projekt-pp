#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "scenario.h"


static int parse_direction(char c, Direction* out) {
	static const char DIRECTION_LETTERS[DIR_COUNT] = { 'N', 'E', 'S', 'W' };
	int i;

	for (i = 0; i < DIR_COUNT; i++)
	{
		if (c == DIRECTION_LETTERS[i]) {
			*out = (Direction)i;
			return 1;
		}
	}
	return 0;
}

int scenario_load(Scenario* sc, Config* cfg, const char* path, char* err, int err_size){
	FILE* file = fopen(path, "r");
	int line_no = 0;
	int previous_step = 0;
	char line[MAX_LINE_LEN];

	if (file == NULL) {
		snprintf(err, err_size, "nie mozna otworzyc pliku '%s'", path);
		return 0;
	}

	sc->count = 0;
	sc->next = 0;

	while (fgets(line, sizeof(line), file)) {
		char dir_char;
		int step;
		char extra;
		Direction dir;

		line_no++;

		if (line[0] == '\n' || line[0] == '#'||line[0] == '\r') {
			continue;
		}
		if (sscanf(line, " %c %d %c", &dir_char, &step, &extra) != 2) {
			snprintf(err, err_size, "linia %d: oczekiwano: WLOT KROK", line_no);
			fclose(file);
			return 0;
		}
		if (parse_direction(dir_char, &dir) == 0) {
			snprintf(err, err_size, "linia %d: nieznany wlot '%c'", line_no, dir_char);
			fclose(file);
			return 0;
		}
		if (step < 0) {
			snprintf(err, err_size, "linia %d: ujemny krok", line_no);
			fclose(file);
			return 0;
		}
		if (step < previous_step) {
			snprintf(err, err_size, "linia %d: krok %d jest mniejszy niz poprzedni (%d)", line_no, step, previous_step);
			fclose(file);
			return 0;
		}
		if (sc->count >= MAX_EVENTS) {
			snprintf(err, err_size, "linia %d: za duzo aut (max: %d)", line_no, MAX_EVENTS);
			fclose(file);
			return 0;
		}

		sc->events[sc->count].step = step;
		sc->events[sc->count].dir = dir;
		sc->count++;
		previous_step = step;
	}
	fclose(file);
	return 1;
}

void scenario_apply(Scenario* sc, Simulation* sim) {
	while (sc->next < sc->count && sc->events[sc->next].step <= sim->current_step) {
		sim_add_vehicle(sim, sc->events[sc->next].dir);
		sc->next++;
	}
}