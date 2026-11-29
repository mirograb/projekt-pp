#include <stdio.h>
#include <string.h>
#include "intersection.h"
#include "simulation.h"
#include "config.h"
#include "scenario.h"
static void check(const char* nazwa, int warunek) {
	printf("%s: %s\n", nazwa, warunek ? "OK" : "BLAD");
}
static void test_scenario(void) {
	Scenario sc;
	char err[128];

	check("ok.txt wczytany", scenario_load(&sc, "scenarios/ok.txt", err, sizeof(err)) == 1);
	check("4 zdarzenia", sc.count == 4);
	check("pierwsze to W", sc.events[0].dir == DIR_WEST);
	check("ostatnie krok 5", sc.events[3].step == 5);

	check("zla litera", scenario_load(&sc, "scenarios/zla_litera.txt", err, sizeof(err)) == 0);
	check("zla litera: komunikat z linia", strstr(err, "linia") != NULL);
	check("zla kolejnosc", scenario_load(&sc, "scenarios/zla_kolejnosc.txt", err, sizeof(err)) == 0);
	check("brak pliku", scenario_load(&sc, "scenarios/nie_ma.txt", err, sizeof(err)) == 0);
}

int main() {
	
	test_scenario();
	return 0;
}
