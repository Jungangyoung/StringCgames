#ifndef DRAW_H
#define DRAW_H

#define DRAW_MAP_Y 1

// colors
#define BULU 77
#define REDU 78
#define WHITO 79
#define GRAYO 80

// color pairs
#define VISIBLE_TILE 1
#define REMEMBERED_TILE 2
#define PLAYER_TILE 3

#define CP_GRAY 4
#define CP_BULU 5

void draw_status_bar();
void draw_everything(void);
void setup_colors(void);

#endif