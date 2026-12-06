#include <stdlib.h>
#include <curses.h>
#include "stats.h"
#include "ui.h"
#include "log.h"


#define UI_TOP_RESERVED  3		// wiersze zarezerwowane na gorze dla statusu

#define UI_SIM_WIDTH    44      // szerokosc lewego panelu
#define UI_SIM_HEIGHT   30      // wysokosc lewego panelu
#define UI_RIGHT_WIDTH  40      // szerokosc prawych paneli
#define UI_LOG_ROWS     17      // dziennik
#define UI_INPUT_ROWS    3      // konsolka
#define UI_HELP_ROWS    10      // komendy

#define PAIR_GREEN 1	        // para - zielone
#define PAIR_RED   2	        // para - czerwone
							    
#define UI_STATUS_ROW  1	    // zmienne odpowiedzialne za-
#define UI_STATUS_COL  2	    // -ulozenie info o kroku i fazie
#define UI_ARM_LEN     8	    // dlugosc ramienia drogi w komorkach
							    
#define UI_LINE_VER   ACS_VLINE	// symbol dla lini pionowej, ew. '|'
#define UI_LINE_HOR   ACS_HLINE	// symbol dla lini poziomej, ew. '-'
#define UI_CAR_CHAR	  ACS_DIAMOND  // symbol auta(diament), w razie problemow zmienic na #

#define UI_CORNER_W 9			// szerokosc panelu informacji dla drogi
#define UI_CORNER_H 4			// wysokosc panelu informacji dla drogi

#define UI_INPUT_LEN 36		// max dlugosc buforu tekstu komendy

struct Ui {
	WINDOW* sim_win;			// lewy panel: symulacja
	WINDOW* log_win;			// prawy: dziennik
	WINDOW* input_win;			// prawy: konsolka
	WINDOW* help_win;			// prawy: komendy
	char input[UI_INPUT_LEN];   // wpisywany tekst
	int input_len;              // ile znakow wpisano
	int typing;
	Log events;					// dziennik
};

typedef struct {
	int cx;						// kolumna lewego gornego rogu srodka
	int cy;						// wiersz lewego gornego rogu srodka
	int vw;						// szerokosc jezdni pionowej
	int hh;						// wysokosc jezdni poziomej
	int mid_row;				// srodkowy rzad
	int mid_col;				// srodkowa kolumna
	int arm;
} Layout;

static void compute_layout(const Simulation* sim, Layout* out) {
	int arm_v, arm_h;
	int total_width, total_height;

	out->vw = (sim->intersection.roads[DIR_NORTH].lane_count + sim->intersection.roads[DIR_SOUTH].lane_count) * 2 + 1;
	out->hh = (sim->intersection.roads[DIR_EAST].lane_count + sim->intersection.roads[DIR_WEST].lane_count) * 2 + 1;

	arm_v = (UI_SIM_HEIGHT - 2 - UI_TOP_RESERVED - out->hh) / 2;
	arm_h = (UI_SIM_WIDTH - 2 - out->vw) / 2;

	out->arm = arm_v;
	if (arm_h < out->arm) {
		out->arm = arm_h;
	}
	if (out->arm > UI_ARM_LEN) {
		out->arm = UI_ARM_LEN;  
	}

	total_width = 2 * out->arm + out->vw;
	total_height = 2 * out->arm + out->hh;
	out->cx = 1 + (UI_SIM_WIDTH - 2 - total_width) / 2 + out->arm;
	out->cy = 1 + UI_TOP_RESERVED + (UI_SIM_HEIGHT - 2 - UI_TOP_RESERVED - total_height) / 2 + out->arm;

	out->mid_row = out->cy + (2 * sim->intersection.roads[DIR_EAST].lane_count);
	out->mid_col = out->cx + (2 * sim->intersection.roads[DIR_NORTH].lane_count);
}

static void cell_pos(const Layout* l, Direction dir, int lane, int k, int* row, int* col) {
	switch (dir) {
		case DIR_NORTH:
			*row = l->cy - 1 - k;
			*col = l->mid_col - 1 - 2 * lane;
			break;
		case DIR_SOUTH:
			*row = l->cy + l->hh + k;
			*col = l->mid_col + 1 + 2 * lane;
			break;
		case DIR_WEST:
			*row = l->mid_row + 1 + 2 * lane;
			*col = l->cx - 1 - k;
			break;
		case DIR_EAST:
			*row = l->mid_row - 1 - 2 * lane;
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
	int last_col_v = l->cx + l->vw - 1;
	int last_row_v = l->cy + l->hh + l->arm - 1;
	int last_row_h = l->cy + l->hh - 1;
	int last_col_h = l->cx + l->vw + l->arm - 1;

	// jezdnie pionowe
	for (col = l->cx; col <= last_col_v; col += 2) {
		// N
		for (row = l->cy - l->arm; row <= l->cy - 1; row++) {
			mvwaddch(win, row, col, UI_LINE_VER);
		}

		// S
		for (row = l->cy + l->hh; row <= last_row_v; row++) {
			mvwaddch(win, row, col, UI_LINE_VER);
		}
	}

	// jezdnie poziome
	for (row = l->cy; row <= last_row_h; row += 2) {
		// W
		for (col = l->cx - l->arm; col <= l->cx - 1; col++) {
			mvwaddch(win, row, col, UI_LINE_HOR);
		}

		// E
		for (col = l->cx + l->vw; col <= last_col_h; col++) {
			mvwaddch(win, row, col, UI_LINE_HOR);
		}
	}
}
static void draw_cars(WINDOW* win, const Layout* l, const Simulation* sim) {
	int waiting, shown;
	int row, col;
	int dir, k, i;
	int pair;

	for (dir = 0; dir < DIR_COUNT; dir++) {
		const Road* road = &sim->intersection.roads[dir];

		if (intersection_is_green(&sim->intersection, (Direction)dir)) {
			pair = PAIR_GREEN;
		}
		else {
			pair = PAIR_RED;
		}
		wattron(win, COLOR_PAIR(pair));

		for (i = 0; i < road->lane_count; i++) {
			waiting = queue_size(&road->lanes[i].queue);
			shown = waiting;
			if (shown > l->arm) {
				shown = l->arm;
			}

			for (k = 0; k < shown; k++) {
				cell_pos(l, (Direction)dir, i, k, &row, &col);
				mvwaddch(win, row, col, UI_CAR_CHAR);
			}

			if (waiting > shown) {
				cell_pos(l, (Direction)dir, i, l->arm, &row, &col);
				mvwprintw(win, row, col, "+%d", waiting - shown);
			}
		}

		wattroff(win, COLOR_PAIR(pair));
	}
}

static void draw_log(WINDOW* win, const Log* events) {
	int size = log_size(events);
	int visible = getmaxy(win) - 2;   
	int start = size - visible;      
	if (start < 0) {
		start = 0;                    
	}
	for (int i = start; i < size; i++)
	{
		mvwprintw(win, i - start + 1, 1, "> %s", log_get(events, i));
	}
}
void ui_log(Ui* ui, const char* text) {
	log_add(&ui->events, text);
}


//rysowanie paneli informacyjnych (kierunek, ilosc w kolejce)
static void draw_corner_panel(WINDOW* win, const Simulation* sim, Direction dir) {
	static const char ARROWS[DIR_COUNT] = { '>', 'v', '<', '^' };
	int row0, col0, last_col;
	last_col = 2 + UI_CORNER_W;
	switch (dir) {
	case DIR_NORTH:
		row0 = 3;
		col0 = 2;
		break;
	case DIR_SOUTH:
		row0 = UI_SIM_HEIGHT - 1 - UI_CORNER_H;
		col0 = UI_SIM_WIDTH - 1 - UI_CORNER_W;
		break;
	case DIR_WEST:
		row0 = UI_SIM_HEIGHT - 1 - UI_CORNER_H;
		col0 = 2;
		break;
	case DIR_EAST:
		row0 = 3;
		col0 = UI_SIM_WIDTH - 1 - UI_CORNER_W;
		break;
	default:
		row0 = 0;
		col0 = 0;
		break;
	}
	WINDOW* sub = derwin(win, UI_CORNER_H, UI_CORNER_W, row0, col0);
	box(sub, 0, 0);
	mvwprintw(sub, 1, 1, "%s %c", direction_name(dir), ARROWS[(int)dir]);
	mvwprintw(sub, 2, 1, "%d / %d", stats_road_waiting(&sim->intersection.roads[dir]), MAX_QUEUE_LEN);
	delwin(sub);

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

int ui_handle_key(Ui* ui, int key, char* out, int out_size) {
	if (!ui->typing) {
		if (key == KEYBIND_COMMAND) {
			ui->typing = 1;
			ui->input_len = 0;
			ui->input[0] = '\0';
		}
		return 0;
	}
	if (key >= 32 && key <= 126 && ui->input_len < UI_INPUT_LEN - 1) {
		ui->input[ui->input_len] = (char)key;
		ui->input_len++;
		ui->input[ui->input_len] = '\0';
	}
	else if (key == '\n' || key == KEY_ENTER || key == '\r') {
		if (ui->input_len > 0) {
			snprintf(out, out_size, "%s", ui->input);
			ui->typing = 0;
			ui->input_len = 0;
			ui->input[0] = '\0';
			return 1;
		}
		return 0;
	}
	else if (key == KEY_BACKSPACE || key == 8 || key == 127) {
		if (ui->input_len > 0) {
			ui->input_len--;
			ui->input[ui->input_len] = '\0';
		}
		return 0;
	}
	else if (key == 27) {
		ui->typing = 0;
		ui->input_len = 0;
		ui->input[0] = '\0';
	}
	return 0;
}

int ui_is_typing(const Ui* ui) {
	return ui->typing;
}

static void ui_draw_help(WINDOW* win) {
	int col0 = 1;
	int row0 = 1;
	mvwprintw(win, row0, col0, " pauza: [%c]	   reset okna: [%c]", KEYBIND_PAUSE, KEYBIND_WIN_RESIZE);
	mvwprintw(win, row0+1, col0, " krok: [spacja]	wyjdz: [%c]", KEYBIND_QUIT);
	mvwprintw(win, row0 + 2, col0, " zapis/odczyt: save|load <plik>");
	mvwprintw(win, row0 + 3, col0, " wczytaj scenariusz: sc <nazwa>");
	mvwprintw(win, row0 + 4, col0, " zielone : green <t>; staty: stats");
	mvwprintw(win, row0 + 5, col0, " liczba pasow: lanes N E S W");
	mvwprintw(win, row0 + 6, col0, " losowy ruch: rd N%% E%% S%% W%% seed");
	mvwprintw(win, row0 + 7, col0, " maks krokow: steps n");
}

static void draw_simulation(WINDOW* win, const Simulation* sim, int paused) {
	Layout layout;

	compute_layout(sim, &layout);
	mvwprintw(win, UI_STATUS_ROW, UI_STATUS_COL, "Krok: %d  Faza: %s", sim->current_step, phase_name(sim->intersection.current_phase));

	if (layout.arm < 1) {
		mvwprintw(win, UI_STATUS_ROW + 2, UI_STATUS_COL, "Za duzo pasow dla okna");
		return;
	}

	draw_cars(win, &layout, sim);
	draw_roads(win, &layout);
	draw_corner_panel(win, sim, DIR_NORTH);
	draw_corner_panel(win, sim, DIR_SOUTH);
	draw_corner_panel(win, sim, DIR_EAST);
	draw_corner_panel(win, sim, DIR_WEST);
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
	Panel->input_len = 0;
	Panel->typing = 0;
	Panel->input[0] = '\0';

	log_init(&Panel->events);
	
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

	draw_frame(ui->sim_win, " SYMULACJA ");
	draw_frame(ui->log_win, " DZIENNIK ");
	draw_log(ui->log_win, &ui->events);

	draw_frame(ui->input_win, " KONSOLA ");
	draw_frame(ui->help_win, " KOMENDY ");
	if (ui->typing) {
		mvwprintw(ui->input_win, 1, 1, "> %s_", ui->input);
	}
	else {
		mvwprintw(ui->input_win, 1, 1, "/ aby wpisac komende");
	}

	draw_simulation(ui->sim_win, sim, paused);
	ui_draw_help(ui->help_win);

	wrefresh(ui->sim_win); // odswieza kazde okno po kolei
	wrefresh(ui->log_win);
	wrefresh(ui->input_win);
	wrefresh(ui->help_win);
}

