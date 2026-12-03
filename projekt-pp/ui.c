#include <stdlib.h>
#include <curses.h>
#include "stats.h"
#include "ui.h"

#define UI_SIM_WIDTH    44      // szerokosc lewego panelu
#define UI_SIM_HEIGHT   30      // wysokosc lewego panelu
#define UI_RIGHT_WIDTH  40      // szerokosc prawych paneli
#define UI_LOG_ROWS     18      // dziennik
#define UI_INPUT_ROWS    3      // konsolka
#define UI_HELP_ROWS     9      // komendy
							    
#define PAIR_GREEN 1	        // para - zielone
#define PAIR_RED   2	        // para - czerwone
							    
#define UI_STATUS_ROW  1	    // zmienne odpowiedzialne za-
#define UI_STATUS_COL  2	    // -ulozenie info o kroku i fazie
#define UI_ARM_LEN     8	    // dlugosc ramienia drogi w komorkach
							    
#define UI_LINE_VER   ACS_VLINE	// symbol dla lini pionowej, ew. '|'
#define UI_LINE_HOR   ACS_HLINE	// symbol dla lini poziomej, ew. '-'
#define UI_CAR_CHAR	  ACS_DIAMOND  // symbol auta(diament), w razie problemow zmienic na #

struct Ui {
	WINDOW* sim_win;			// lewy panel: symulacja
	WINDOW* log_win;			// prawy: dziennik
	WINDOW* input_win;			// prawy: konsolka
	WINDOW* help_win;			// prawy: komendy
};

typedef struct {
	int cx;						// kolumna lewego gornego rogu srodka
	int cy;						// wiersz lewego gornego rogu srodka
	int vw;						// szerokosc jezdni pionowej
	int hh;						// wysokosc jezdni poziomej
} Layout;

static void compute_layout(const Simulation* sim, Layout* out) { // wyznaczanie srodka, wysokosci, szerokosci skrzyzowania
	int total_width = 0;
	int total_height = 0;

	out->vw = (sim->intersection.roads[DIR_NORTH].lane_count + sim->intersection.roads[DIR_SOUTH].lane_count) * 2 + 1;
	out->hh = (sim->intersection.roads[DIR_EAST].lane_count + sim->intersection.roads[DIR_WEST].lane_count) * 2 + 1;
	total_width = (2 * UI_ARM_LEN) + out->vw;
	total_height = (2 * UI_ARM_LEN) + out->hh;
	out->cx = 1 + (UI_SIM_WIDTH - 2 - total_width) / 2 + UI_ARM_LEN;
	out->cy = 1 + (UI_SIM_HEIGHT - 2 - total_height) / 2 + UI_ARM_LEN;
}

static void cell_pos(const Layout* l, Direction dir, int lane, int k, int* row, int* col) {
	(void)lane;
	switch (dir) {
		case DIR_NORTH:
			*row = l->cy - 1 - k;
			*col = l->cx + 1;
			break;
		case DIR_SOUTH:
			*row = l->cy + l->hh + k;
			*col = l->cx + l->vw - 2;
			break;
		case DIR_WEST:
			*row = l->cy + 1;
			*col = l->cx - 1 - k;
			break;
		case DIR_EAST:
			*row = l->cy + l->hh - 2;
			*col = l->cx + l->vw + k;
			break;
		default:
			*row = 0;
			*col = 0;
			break;
	}
}

static void draw_roads(WINDOW* win, const Layout* l) {
	int col;
	int row;
	int last_col_v = l->cx + l->vw - 1;                  // ostatnia kolumna jezdni pionowej
	int last_row_v = l->cy + l->hh + UI_ARM_LEN - 1;     // ostatni wiersz ramienia S
	int last_row_h = l->cy + l->hh - 1;                  // ostatni wiersz jezdni poziomej
	int last_col_h = l->cx + l->vw + UI_ARM_LEN - 1;     // ostatnia kolumna ramienia E

	// jezdnie pionowe
	for (col = l->cx; col <= last_col_v; col += 2) {
		//N
		for (row = l->cy - UI_ARM_LEN; row <= l->cy - 1; row++) {
			mvwaddch(win, row, col, UI_LINE_VER);
		}

		//S
		for (row = l->cy + l->hh; row <= last_row_v; row++) {
			mvwaddch(win, row, col, UI_LINE_VER);
		}
	}

	// jezdnie poziome
	for (row = l->cy; row <= last_row_h; row += 2) {

		//W
		for (col = l->cx - UI_ARM_LEN; col <= l->cx - 1; col++) {
			mvwaddch(win, row, col, UI_LINE_HOR);
		}

		//E
		for (col = l->cx + l->vw; col <= last_col_h; col++) {
			mvwaddch(win, row, col, UI_LINE_HOR);
		}
	}
}
static void draw_cars(WINDOW* win, const Layout* l, const Simulation* sim) {
	int waiting = 0;
	int shown = 0;
	int row, col;
	int dir, k;
	int pair;
	int overflow=0;

	for (dir = 0; dir <= DIR_COUNT-1; dir++)
	{
		const Road* road = &sim->intersection.roads[dir];
		waiting = stats_road_waiting(road);
		shown = waiting;
		if (waiting > UI_ARM_LEN) {
			overflow = waiting - UI_ARM_LEN;
			shown = UI_ARM_LEN;
		}

		if (intersection_is_green(&sim->intersection, (Direction)dir)) {
			pair = PAIR_GREEN;
		}
		else {
			pair = PAIR_RED;
		}
		wattron(win, COLOR_PAIR(pair));

		for (k = 0; k < shown; k++)
		{
			cell_pos(l, (Direction)dir, 0, k, &row, &col);
			mvwaddch(win, row, col, UI_CAR_CHAR);
		}
		if (waiting > UI_ARM_LEN) {
			cell_pos(l, dir, 0, UI_ARM_LEN, &row, &col);
			mvwprintw(win, row, col, "+%d", waiting - shown);
		}
		

		wattroff(win, COLOR_PAIR(pair));

	}
}

static void draw_frame(WINDOW* win, const char* title) { // rysowanie okna (ramki i nazwy)
	werase(win);
	box(win, 0, 0);
	mvwprintw(win, 0, 2, "%s", title);
}

static void ui_window_redraw(WINDOW* win) { // resize-owanie okna (jak ktos zmieni rozmiar okna)
	touchwin(win);
	wrefresh(win);
}

static void draw_simulation(WINDOW* win, const Simulation* sim, int paused) {
	Layout layout;
	compute_layout(sim, &layout);
	mvwprintw(win, UI_STATUS_ROW, UI_STATUS_COL, "Krok: %d  Faza: %s", sim->current_step, phase_name(sim->intersection.current_phase));
	draw_cars(win, &layout, sim);
	draw_roads(win, &layout);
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

