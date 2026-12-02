#include <stdlib.h>
#include <curses.h>
#include "ui.h"

#define UI_SIM_WIDTH    44   // szerokosc lewego panelu
#define UI_SIM_HEIGHT   24   // wysokosc lewego panelu
#define UI_RIGHT_WIDTH  40   // szerokosc prawych paneli
#define UI_LOG_ROWS     14   // dziennik
#define UI_INPUT_ROWS    3   // konsolka
#define UI_HELP_ROWS     7   // komendy

#define PAIR_GREEN 1   // para kolorow - zielone
#define PAIR_RED   2   // para kolorow - czerwone

struct Ui {
	WINDOW* sim_win;       // lewy panel: symulacja
	WINDOW* log_win;       // prawy: dziennik
	WINDOW* input_win;     // prawy: konsolka
	WINDOW* help_win;      // prawy: komendy
};

Ui* ui_create(void) {
	Ui* Panel;
	Panel = malloc(sizeof(Ui));
	if (Panel == NULL) {
		return NULL;
	}
	initscr();
	cbreak();                 // klawisze bez czekania na Enter
	noecho();                 // nie pokazuj wpisywanych znakow
	keypad(stdscr, TRUE);     // obsluga klawiszy specjalnych
	nodelay(stdscr, TRUE);    // wpisywanie z klawiatury nie blokuje petli symulacji
	curs_set(0);              // ukryj kursor 
	start_color();
	init_pair(PAIR_GREEN, COLOR_GREEN, COLOR_BLACK);
	init_pair(PAIR_RED, COLOR_RED, COLOR_BLACK);

	Panel->sim_win = newwin(UI_SIM_HEIGHT, UI_SIM_WIDTH, 0, 0);
	Panel->log_win = newwin(UI_LOG_ROWS, UI_RIGHT_WIDTH, 0, UI_SIM_WIDTH);
	Panel->input_win = newwin(UI_INPUT_ROWS, UI_RIGHT_WIDTH, UI_LOG_ROWS, UI_SIM_WIDTH);
	Panel->help_win = newwin(UI_HELP_ROWS, UI_RIGHT_WIDTH, UI_LOG_ROWS + UI_INPUT_ROWS, UI_SIM_WIDTH);
	if (Panel->sim_win == NULL || Panel->log_win == NULL || Panel->input_win == NULL || Panel->help_win == NULL) {
		ui_destroy(Panel);
		return NULL;
	}

	return Panel;
}

void ui_destroy(Ui* ui) {
	if (ui == NULL) {
		return;
	}

	if (ui->sim_win != NULL) {
		delwin(ui->sim_win);
	}
	if (ui->log_win != NULL) {
		delwin(ui->log_win);
	}
	if (ui->input_win != NULL) {
		delwin(ui->input_win);
	}
	if (ui->help_win != NULL) {
		delwin(ui->help_win);
	}

	endwin();
	free(ui);
}

int ui_read_key(Ui* ui) {
	(void)ui;
	return getch();
}
static void draw_frame(WINDOW* win, const char* title) {
	werase(win);
	box(win, 0, 0);
	mvwprintw(win, 0, 2, title);
	wrefresh(win);
}

void ui_draw(Ui* ui, const Simulation* sim, int paused) {
	(void)sim;
	(void)paused;

	draw_frame(ui->sim_win, " SYMULACJA ");
	draw_frame(ui->log_win, " DZIENNIK ");
	draw_frame(ui->input_win, " KONSOLA ");
	draw_frame(ui->help_win, " KOMENDY ");
	
}

void ui_sleep(int ms) {
	napms(ms);
}