#include <stdio.h>
#include "simulation.h"


int stats_road_served(const Road* road) {
	int total_served = 0;
	int j;

	for (j = 0; j < road->lane_count; j++)// pasy (kazdy kierunek moze miec rozna ilosc pasow)
	{
		total_served += road->lanes[j].served;
	}
	return total_served;

}

int stats_road_waiting(const Road* r) {
	int road_waiting = 0;
	int i, j;

	for (i = 0; i < r->lane_count; i++)
	{
		road_waiting += queue_size(&r->lanes[i].queue);
	}
	return road_waiting;
}

int stats_road_total_wait(const Road* r) {
	int wait_time = 0;
	int i, j;

	for (i = 0; i < r->lane_count; i++)
	{
		wait_time += r->lanes[i].total_wait;
	}
	return wait_time;
}

int  stats_total_served(const Intersection* x) {
	int total_served = 0;
	int i, j;

	for (i = 0; i < DIR_COUNT; i++) // drogi
	{
		total_served += stats_road_served(&x->roads[i]);
	}
	return total_served;
}

int  stats_total_waiting(const Intersection* x){
	int total_waiting = 0;
	int i, j;

	for (i = 0; i < DIR_COUNT; i++) // drogi
	{
		total_waiting += stats_road_waiting(&x->roads[i]);
	}
	return total_waiting;
}

int  stats_total_rejected(const Intersection* x) {
	int total_rejected = 0;
	int i, j;

	for (i = 0; i < DIR_COUNT; i++) // drogi
	{
		for (j = 0; j < x->roads[i].lane_count; j++)// pasy (kazdy kierunek moze miec rozna ilosc pasow)
		{
			total_rejected += x->roads[i].lanes[j].rejected;
		}
	}
	return total_rejected;
}

int  stats_peak_queue(const Road* road) {
	int peak = 0;
	int i;

	for (i = 0; i < road->lane_count; i++)
	{
		if (road->lanes[i].max_queue_len > peak) {
			peak = road->lanes[i].max_queue_len;
		}
	}
	
	return peak;
}

double stats_total_avg_wait(const Intersection* x) {
	int i;
	int sum_time = 0;
	int served = 0;

	for ( i = 0;  i < DIR_COUNT;  i++)
	{
		sum_time += stats_road_total_wait(&x->roads[i]);
		served += stats_road_served(&x->roads[i]);
	}

	if (served == 0) {
		return 0.0;
	}

	return (double)sum_time / (double)served;
}

// wyswietlanie krokow, ilosci obsluzonych i odrzuconych aut(lacznie), oraz ile czeka i maksymalnie czekalo na kazdej z drog;
void stats_print_summary(const Simulation* sim) {
	int i;

	printf("Krokow: %d\n", sim->current_step);
	printf("Obsluzone: %d\n", stats_total_served(&sim->intersection));
	printf("Odrzucone: %d\n", stats_total_rejected(&sim->intersection));

	for (i = 0; i < DIR_COUNT; i++) {
		const Road* road = &sim->intersection.roads[i];

		printf("%s: oczekuje %d, rekord %d\n",
			direction_name((Direction)i),
			stats_road_waiting(road),
			stats_peak_queue(road));
	}
}

void stats_print_state(const Simulation* sim) {
	int i;

	printf("Krok: %d | faza: %s |",
		sim->current_step,
		phase_name(sim->intersection.current_phase));

	for (i = 0; i < DIR_COUNT; i++) {
		printf(" %s:%d",
			direction_name((Direction)i),
			stats_road_waiting(&sim->intersection.roads[i]));
	}

	printf("\n");
}