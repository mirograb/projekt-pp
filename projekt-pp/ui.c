#include <stdlib.h>
#include <curses.h>
#include "ui.h"

#define UI_SIM_WIDTH    44   // szerokosc lewego panelu
#define UI_SIM_HEIGHT   24   // wysokosc lewego panelu
#define UI_RIGHT_WIDTH  40   // szerokosc prawych paneli
#define UI_LOG_ROWS     14   // dziennik
#define UI_INPUT_ROWS    3   // konsolka
#define UI_HELP_ROWS     7   // komendy

#define PAIR_GREEN 1   // para - zielone
#define PAIR_RED   2   // para - czerwone

#define UI_STATUS_ROW  1   /* wiersz statusu w lewym panelu */
#define UI_STATUS_COL  2   /* kolumna statusu, odsuniecie od ramki */

struct Ui {
	WINDOW* sim_win;       // lewy panel: symulacja
	WINDOW* log_win;       // prawy: dziennik
	WINDOW* input_win;     // prawy: konsolka
	WINDOW* help_win;      // prawy: komendy
};

static void draw_frame(WINDOW* win, const char* title) { // rysowanie okna (ramki i nazwa)
	werase(win);
	box(win, 0, 0);
	mvwprintw(win, 0, 2, "%s", title);
}

static void ui_window_redraw(WINDOW* win) { // resize-owanie okna (jak ktos zmieni rozmiar okna)
	touchwin(win);
	wrefresh(win);
}

static void draw_simulation(WINDOW* win, const Simulation* sim, int paused) {
	mvwprintw(win, UI_STATUS_ROW, UI_STATUS_COL, "Krok: %d  Faza: %s", sim->current_step, phase_name(sim->intersection.current_phase));
	if (paused) {
		mvwprintw(win, UI_STATUS_ROW + 1, UI_STATUS_COL, "PAUZA");
	}
}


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
	resize_term(UI_SIM_HEIGHT, UI_SIM_WIDTH + UI_RIGHT_WIDTH); // zmiana rozmiaru konsoli [opakowane]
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


void ui_window_resize(Ui* ui) {
	resize_term(UI_SIM_HEIGHT, UI_SIM_WIDTH + UI_RIGHT_WIDTH);
	clear();
	refresh();
	ui_window_redraw(ui->sim_win);
	ui_window_redraw(ui->log_win);
	ui_window_redraw(ui->input_win);
	ui_window_redraw(ui->help_win);
}

void ui_sleep(int ms) {
	napms(ms);
}


void ui_draw(Ui* ui, const Simulation* sim, int paused) {
	(void)sim;
	(void)paused;

	draw_frame(ui->sim_win, " SYMULACJA ");
	draw_frame(ui->log_win, " DZIENNIK ");
	draw_frame(ui->input_win, " KONSOLA ");
	draw_frame(ui->help_win, " KOMENDY ");

	draw_simulation(ui->sim_win, sim, paused);

	wrefresh(ui->sim_win); // odswieza kazde okno po kolei
	wrefresh(ui->log_win);
	wrefresh(ui->input_win);
	wrefresh(ui->help_win);
}