#include <pdcurses.h>

#define PARA_ZIELONA 1

int main(void)
{
    initscr();                 /* start trybu curses */
    cbreak();                  /* klawisze bez czekania na Enter */
    noecho();                  /* nie pokazuj wciskanych znaków */
    keypad(stdscr, TRUE);      /* obsługa strzałek */
    start_color();
    init_pair(PARA_ZIELONA, COLOR_GREEN, COLOR_BLACK);

    attron(COLOR_PAIR(PARA_ZIELONA));
    mvprintw(1, 2, "PDCurses dziala!");
    attroff(COLOR_PAIR(PARA_ZIELONA));
    mvprintw(3, 2, "Nacisnij dowolny klawisz...");
    refresh();

    getch();
    endwin();                  /* przywrócenie terminala */
    return 0;
}