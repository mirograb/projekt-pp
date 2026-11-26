#include <stdio.h>
#include "intersection.h"
#include "simulation.h"
#include "config.h"
static void check(const char* nazwa, int warunek) {
	printf("%s: %s\n", nazwa, warunek ? "OK" : "BLAD");
}

int main() {
	/*test_sim_init();
	test_sim_add_vehicle();*/

	test_sim_step();
	return 1;
}
