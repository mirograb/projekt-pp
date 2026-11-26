#include "intersection.h"
#include "simulation.h"
#include "config.h"

static void test_sim_init(void) {
	Config cfg;
	Simulation sim;

	config_init_default(&cfg);
	check("sim_init poprawny zwraca 1", sim_init(&sim, &cfg) == 1);
	check("krok 0", sim.current_step == 0);
	check("id 0", sim.next_vehicle_id == 0);
	check("faza NS", sim.intersection.current_phase == PHASE_NS);

	cfg.total_steps = -1;
	check("ujemne total_steps zwraca 0", sim_init(&sim, &cfg) == 0);

	config_init_default(&cfg);
	cfg.green_time = 3;
	check("green_time 3 zwraca 0", sim_init(&sim, &cfg) == 1);
}

static void test_sim_add_vehicle(void) {
	Config cfg;
	Simulation sim;

	config_init_default(&cfg);
	sim_init(&sim, &cfg);

	check("add N zwraca 1", sim_add_vehicle(&sim, DIR_NORTH) == 1);
	check("kolejka N ma 1", queue_size(&sim.intersection.roads[DIR_NORTH].lanes[0].queue) == 1);
	check("id zwiekszone", sim.next_vehicle_id == 1);
	check("zly wlot zwraca 0", sim_add_vehicle(&sim, (Direction)7) == 0);
	check("id bez zmian po zlym wlocie", sim.next_vehicle_id == 1);
}

/* przypadek: tabelka "na sucho", green_time = 3, auta: 0 N, 0 N, 1 E */
static void test_sim_step(void) {
	Config cfg;
	Simulation sim;
	Lane* n;
	Lane* e;

	config_init_default(&cfg);
	cfg.green_time = 3;   /* kroki symulacji */
	sim_init(&sim, &cfg);

	n = &sim.intersection.roads[DIR_NORTH].lanes[0];
	e = &sim.intersection.roads[DIR_EAST].lanes[0];

	/* krok 0: dwa auta na N, faza NS, jedno przejezdza od razu */
	sim_add_vehicle(&sim, DIR_NORTH);
	sim_add_vehicle(&sim, DIR_NORTH);
	sim_step(&sim);
	check("krok 0: N ma 1 auto", queue_size(&n->queue) == 1);
	check("krok 0: served N == 1", n->served == 1);
	check("krok 0: current_step == 1", sim.current_step == 1);

	/* krok 1: auto na E stoi na czerwonym, drugie z N przejezdza */
	sim_add_vehicle(&sim, DIR_EAST);
	sim_step(&sim);
	check("krok 1: N puste", queue_size(&n->queue) == 0);
	check("krok 1: served N == 2", n->served == 2);
	check("krok 1: E stoi", queue_size(&e->queue) == 1);
	check("krok 1: total_wait N == 1", n->total_wait == 1);

	/* krok 2: nadal NS, E czeka; po kroku faza sie zmienia */
	sim_step(&sim);
	check("krok 2: E nadal stoi", queue_size(&e->queue) == 1);
	check("po 3 krokach faza EW", sim.intersection.current_phase == PHASE_EW);

	/* krok 3: faza EW, auto z E przejezdza po czekaniu 2 krokow */
	sim_step(&sim);
	check("krok 3: E puste", queue_size(&e->queue) == 0);
	check("krok 3: served E == 1", e->served == 1);
	check("krok 3: total_wait E == 2", e->total_wait == 2);
}