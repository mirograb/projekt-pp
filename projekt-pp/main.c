#include <stdio.h>
#include "intersection.h"
#include "simulation.h"
#include "config.h"
static void check(const char* nazwa, int warunek) {
	printf("%s: %s\n", nazwa, warunek ? "OK" : "BLAD");
}

int main() {
	
	test_stats_wiele_pasow();

	return 0;
}
