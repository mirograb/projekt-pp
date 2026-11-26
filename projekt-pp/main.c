#include <stdio.h>
#include "intersection.h"
static void check(const char* nazwa, int warunek) {
	printf("%s: %s\n", nazwa, warunek ? "OK" : "BLAD");
}


int main() {
	test_update_lights();
	return 1;
}