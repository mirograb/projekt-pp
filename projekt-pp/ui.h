#ifndef UI_H
#define UI_H

#include "simulation.h"

typedef struct Ui Ui;   /* definicja w ui.c, main widzi tylko wskaznik */

Ui* ui_create(void);   /* initscr, okna; NULL przy bledzie */
void ui_destroy(Ui* ui);   /* delwin, endwin, free */
void ui_draw(Ui* ui, const Simulation* sim, int paused);
int  ui_read_key(Ui* ui);
void ui_sleep(int ms);

#endif /* UI_H */