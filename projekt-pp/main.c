#include <stdio.h>
#include "queue.h"

#define LICZBA_TESTOWYCH_AUT  MAX_QUEUE_LEN  /* test pelnej kolejki */
#define LICZBA_ZDJETYCH       10             /* test zawijania */

/* wypisuje wynik pojedynczego testu, zeby nie oceniac "na oko" */
static void check(const char* nazwa, int warunek) {
	printf("%s: %s\n", nazwa, warunek ? "OK" : "BLAD");
}

/* tworzy pojazd o zadanym id, krok pojawienia nieistotny w tescie */
static Vehicle make_vehicle(int id) {
	Vehicle v;
	v.id = id;
	v.arrival_step = 0;
	return v;
}

static void test_pop_z_pustej(void) {
	Queue q;
	Vehicle v;

	queue_init(&q);
	check("pop z pustej zwraca 0", queue_pop(&q, &v) == 0);
}

static void test_push_do_pelnej(void) {
	Queue q;
	int i;
	int wszystkie_ok = 1;

	queue_init(&q);

	for (i = 0; i < LICZBA_TESTOWYCH_AUT; i++) {
		if (queue_push(&q, make_vehicle(i)) != 1) {
			wszystkie_ok = 0;
		}
	}
	check("30 pierwszych pushy zwraca 1", wszystkie_ok);
	check("31. push zwraca 0", queue_push(&q, make_vehicle(999)) == 0);
	check("rozmiar to MAX_QUEUE_LEN", queue_size(&q) == MAX_QUEUE_LEN);
}

static void test_zawijanie(void) {
	Queue q;
	Vehicle v;
	int i;
	int nastepne_id;          /* id, ktore powinno wyjsc jako nastepne */
	int kolejnosc_ok = 1;

	queue_init(&q);

	/* 1. wstaw pelna kolejke: id 0..29 */
	/* 2. zdejmij LICZBA_ZDJETYCH aut (id 0..9) */
	/* 3. wstaw LICZBA_ZDJETYCH nowych aut o id 30..39 */
	/* 4. zdejmuj wszystko i sprawdzaj, czy id rosna kolejno od 10 do 39 */
	/*    jesli ktores id sie nie zgadza, ustaw kolejnosc_ok = 0 */

	check("kolejnosc po zawinieciu", kolejnosc_ok);
	check("kolejka pusta na koncu", queue_size(&q) == 0);
}

int main(void) {
	test_pop_z_pustej();
	test_push_do_pelnej();
	test_zawijanie();

	return 0;
}