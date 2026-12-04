#ifndef UI_H
#define UI_H

#include "simulation.h"

typedef struct Ui Ui;  // deklarajca interfejsu

Ui* ui_create(void);   // inicjalizacja okna
void ui_destroy(Ui* ui);   // delwin, endwin, free
void ui_draw(Ui* ui, const Simulation* sim, int paused); // rysowanie sekcji
int  ui_read_key(Ui* ui);
void ui_window_resize(Ui* ui); // reset wielkosci okna
void ui_sleep(int ms);
void ui_handle_key(Ui* ui, int key); // zapisywanie do bufora
int ui_is_typing(const Ui* ui);// czy w ui jest pisane (komenda)

#endif 