#include <stdio.h>
#include "intersection.h"

/* wypisuje wynik pojedynczego testu, zeby nie oceniac "na oko" */
static void check(const char* nazwa, int warunek) {
	printf("%s: %s\n", nazwa, warunek ? "OK" : "BLAD");
}

/* pomocnicza make_vehicle i check zostaja z testow kolejki,
   ale make_vehicle potrzebuje teraz arrival_step jako parametru */
static Vehicle make_vehicle_at(int id, int arrival_step) {
	Vehicle v;
	v.id = id;
	v.arrival_step = arrival_step;
	return v;
}

/* przypadek 1: pierwsze auto ustawia rekord na 1, nic nie odrzucono */
static void test_lane_dodanie(void) {
	Lane lane;

	lane_init(&lane);
	check("add na pustym pasie zwraca 1", lane_add_vehicle(&lane, make_vehicle_at(1, 0)) == 1);
	check("rekord kolejki == 1", lane.max_queue_len == 1);
	check("rejected == 0", lane.rejected == 0);
}

/* przypadek 2: pelny pas odrzuca nadmiarowe auto */
static void test_lane_przepelnienie(void) {
	Lane lane;
	int i;

	lane_init(&lane);

	/* TODO: petla dodajaca MAX_QUEUE_LEN aut (make_vehicle_at(i, 0)) */
	for (i = 0; i < MAX_QUEUE_LEN; i++)
	{
		lane_add_vehicle(&lane, make_vehicle_at(i, 0));
	}

	check("auto ponad limit zwraca 0", lane_add_vehicle(&lane, make_vehicle_at(999, 0)) == 0);
	check("rejected == 1", lane.rejected == 1);
	check("rekord == MAX_QUEUE_LEN", lane.max_queue_len == MAX_QUEUE_LEN);
}

/* przypadek 3: czas oczekiwania = krok przejazdu - arrival_step */
static void test_lane_zwolnienie(void) {
	Lane lane;
	Vehicle out;

	lane_init(&lane);
	lane_add_vehicle(&lane, make_vehicle_at(1, 2));

	/* TODO: wywolaj lane_release_vehicle na kroku 5 i zapisz wynik */
	check("lane release dziala", lane_release_vehicle(&lane, 5, &out));
	check("release zwraca 1", /* wynik */ 1);
	check("total_wait == 3", lane.total_wait == 3);
	check("served == 1", lane.served == 1);
	check("zwolnione auto ma id 1", out.id == 1);
	check("release z pustego zwraca 0", lane_release_vehicle(&lane, 6, &out) == 0);
	check("served nadal 1", lane.served == 1);
}

/* przypadek 4: niepoprawna liczba pasow jest odrzucana */
static void test_road_init(void) {
	Road road;

	check("lane_count 0 zwraca 0", road_init(&road, DIR_NORTH, 0) == 0);
	check("laneCount +1 ", road_init(&road, DIR_NORTH, MAX_LANES + 1) == 0);
	check("laneCount +1 ", road_init(&road, DIR_NORTH, MAX_LANES) == 1);
	/* TODO: lane_count == MAX_LANES + 1 */
	/* TODO: lane_count == MAX_LANES zwraca 1 */
}

/* przypadek 5: wybor pasa z najkrotsza kolejka */
static void test_road_wybor_pasa(void) {
	Vehicle v;
	Road road;

	road_init(&road, DIR_NORTH, 2);

	check("remis (oba puste) -> pas 0", road_choose_lane(&road) == 0);
	lane_add_vehicle(&road.lanes[0], make_vehicle_at(1, 0));
	lane_add_vehicle(&road.lanes[0], make_vehicle_at(2, 0));

	/* TODO: dodaj 2 auta do pasa 0: lane_add_vehicle(&road.lanes[0], ...) */

	check("pas 0 ma 2 auta -> pas 1", road_choose_lane(&road) == 1);
}

int main() {
	test_lane_dodanie();
	test_lane_przepelnienie();
	test_lane_zwolnienie();
	test_road_init();
	test_road_wybor_pasa();

	return 1;
}