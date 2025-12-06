#include <graphics.h>
#include <dos.h>
#include <math.h>
#include <stdlib.h>
#include <conio.h>

union REGS i, o;
int leftcolor[15];
int size = 1;

// Function Declarations
void welcome();

void loading();
int get_key();
void draw_color_panel();
void draw_shape_panel();
void change_color(int x, int y);
void change_size(int x, int y);
char change_shape(int x, int y);
void display_out_of_range_message();
int is_within_bounds(int x1, int y1, int x2, int y2);
void showmouseptr();
void hidemouseptr();
void restrictmouseptr(int x1, int y1, int x2, int y2);
void getmousepos(int *button, int *x, int *y);

// Mouse & Keyboard
int get_key() {
    i.h.ah = 0;
    int86(22, &i, &o);
    return (o.h.ah);
}

void showmouseptr() {
    i.x.ax = 1;
    int86(0x33, &i, &o);
}

void hidemouseptr() {
    i.x.ax = 2;
    int86(0x33, &i, &o);
}

void restrictmouseptr(int x1, int y1, int x2, int y2) {
    i.x.ax = 7; i.x.cx = x1; i.x.dx = x2; int86(0x33, &i, &o);
    i.x.ax = 8; i.x.cx = y1; i.x.dx = y2; int86(0x33, &i, &o);
}

void getmousepos(int *button, int *x, int *y) {
    i.x.ax = 3;
    int86(0x33, &i, &o);
    *button = o.x.bx;
    *x = o.x.cx;
    *y = o.x.dx;
}

// Interface Panels
void draw_color_panel() {
    int left, top, c, color;
    left = 100;
    top = 436;
    color = getcolor();
    setcolor(GREEN);
    rectangle(4, 431, 635, 457);
    line(500, 431, 500, 457);
    setcolor(RED);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(510, 436, "1");
    outtextxy(530, 436, "2");
    outtextxy(550, 436, "3");
    outtextxy(570, 436, "4");
    outtextxy(590, 436, "5");
    outtextxy(610, 436, "6");

    for (c = 1; c <= 15; c++) {
	setfillstyle(SOLID_FILL, c);
	bar(left, top, left + 16, top + 16);
	leftcolor[c - 1] = left;
	left += 26;
    }
    setcolor(color);
}

void draw_shape_panel() {
    int left, top, c, color;
    left = 529;
    top = 45;
    color = getcolor();
    setcolor(GREEN);
    rectangle(525, 40, 633, 255);
    for (c = 1; c <= 7; c++) {
	rectangle(left, top, left + 100, top + 25);
	top += 30;
    }
    setcolor(RED);
    settextstyle(SMALL_FONT, HORIZ_DIR, 5); // smaller font to fit boxes
    outtextxy(530, 50, "Bar");
    outtextxy(530, 80, "Line");
    outtextxy(530, 110, "Pixel");
    outtextxy(530, 140, "Ellipse");
    outtextxy(530, 170, "Freehand");
    outtextxy(530, 200, "Rectangle");
    outtextxy(530, 230, "Clear");
    settextstyle(SMALL_FONT, HORIZ_DIR, 4);
    outtextxy(527, 410, "Brush Size");
    setcolor(color);
}

// Color / Shape / Size
void change_color(int x, int y) {
    int c;
    for (c = 0; c <= 13; c++) {
	if (x > leftcolor[c] && x < leftcolor[c + 1] && y > 437 && y < 453)
	    setcolor(c + 1);
	if (x > leftcolor[14] && x < 505 && y > 437 && y < 453)
	    setcolor(WHITE);
    }
}

void change_size(int x, int y) {
    if (x > 510 && x < 525 && y > 431 && y < 457)
	size = 1;
    else if (x > 530 && x < 545 && y > 431 && y < 457)
	size = 2;
    else if (x > 550 && x < 565 && y > 431 && y < 457)
	size = 3;
    else if (x > 570 && x < 585 && y > 431 && y < 457)
	size = 4;
    else if (x > 590 && x < 605 && y > 431 && y < 457)
	size = 5;
    else if (x > 610 && x < 635 && y > 431 && y < 457)
	size = 6;
}

char change_shape(int x, int y) {
    if (x > 529 && x < 625 && y > 45 && y < 70) return 'b';
    else if (x > 529 && x < 625 && y > 75 && y < 100) return 'l';
    else if (x > 529 && x < 625 && y > 105 && y < 130) return 'p';
    else if (x > 529 && x < 625 && y > 135 && y < 160) return 'e';
    else if (x > 529 && x < 625 && y > 165 && y < 190) return 'f';
    else if (x > 529 && x < 625 && y > 195 && y < 220) return 'r';
    else if (x > 529 && x < 625 && y > 225 && y < 250) return 'c';
    return 'x';
}

int is_within_bounds(int x1, int y1, int x2, int y2) {
    return (x1 >= 2 && x1 <= 518 && y1 >= 2 && y1 <= 427 && x2 >= 2 && x2 <= 518 && y2 >= 2 && y2 <= 427);
}

void display_out_of_range_message() {
    int currentColor = getcolor();
    int currentBKColor = getbkcolor();
    setviewport(0, 0, getmaxx(), getmaxy(), 1);
    setcolor(RED);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(529, 324, "Out of Range!");
    delay(1000);
    setcolor(currentBKColor);
    outtextxy(529, 324, "Out of Range!");
    setviewport(1, 1, 519, 428, 1);
    setcolor(currentColor);
}

// Main
void main() {
    int gd = DETECT, gm;
    int maxx, maxy, x, y, button, temp1, temp2, key, color;
    char ch = 'f';
    initgraph(&gd, &gm, "C:\\Turboc3\\BGI");

    welcome();


    cleardevice();
    loading();
    cleardevice();

    maxx = getmaxx();
    maxy = getmaxy();
    setcolor(BLUE);
    rectangle(0, 0, maxx, maxy);
    setcolor(WHITE);
    settextstyle(8, HORIZ_DIR, 2);
    outtextxy(maxx / 2 - 180, maxy - 28, "Press Esc for Exit");

    draw_color_panel();
    draw_shape_panel();

    setviewport(1, 1, maxx - 1, maxy - 1, 1);
    restrictmouseptr(1, 1, maxx - 1, maxy - 1);
    showmouseptr();
    rectangle(2, 2, 518, 427);
    setviewport(1, 1, 519, 428, 1);

    while (1) {
	if (kbhit()) {
	    key = get_key();
	    if (key == 1) {
		closegraph();
		exit(0);
	    }
	}

	getmousepos(&button, &x, &y);
	if (button == 1) {
	    if (x > 4 && x < 480 && y > 431 && y < 457) { change_color(x, y); continue; }
	    if (x > 529 && x < 625 && y > 40 && y < 250) { ch = change_shape(x, y); continue; }
	    if (x > 390 && x < 635 && y > 431 && y < 457) { change_size(x, y); continue; }

	    temp1 = x; temp2 = y;

	    // Freehand drawing
	    if (ch == 'f') {
		hidemouseptr();
		while (button == 1) {
		    setfillstyle(SOLID_FILL, getcolor());
		    fillellipse(temp1, temp2, size, size);
		    temp1 = x; temp2 = y;
		    getmousepos(&button, &x, &y);
		}
		showmouseptr();
	    }

	    // Pixel drawing
	    if (ch == 'p') {
		hidemouseptr();
		while (button == 1) {
		    putpixel(x, y, getcolor());
		    getmousepos(&button, &x, &y);
		}
		showmouseptr();
	    }

	    // Wait until release, then draw final shape
	    while (button == 1) getmousepos(&button, &x, &y);
	    hidemouseptr();

	    if (ch == 'b') {
		if (is_within_bounds(temp1, temp2, x, y)) {
		    setfillstyle(SOLID_FILL, getcolor());
		    bar(temp1, temp2, x, y);
		} else display_out_of_range_message();
	    } else if (ch == 'l') {
		if (is_within_bounds(temp1, temp2, x, y))
		    line(temp1, temp2, x, y);
		else display_out_of_range_message();
	    } else if (ch == 'e') {
		if (is_within_bounds(temp1 - abs(x - temp1), temp2 - abs(y - temp2),
				     temp1 + abs(x - temp1), temp2 + abs(y - temp2)))
		    ellipse(temp1, temp2, 0, 360, abs(x - temp1), abs(y - temp2));
		else display_out_of_range_message();
	    } else if (ch == 'r') {
		if (is_within_bounds(temp1, temp2, x, y))
		    rectangle(temp1, temp2, x, y);
		else display_out_of_range_message();
	    } else if (ch == 'c') {
		ch = 'f';
		clearviewport();
		color = getcolor();
		setcolor(WHITE);
		rectangle(2, 2, 518, 427);
		setcolor(color);
	    }
	    showmouseptr();
	}
    }
}

// Welcome / Loading
void welcome() {
    rectangle(25, getmaxy() - 25, getmaxx() - 25, 25);
    rectangle(5, getmaxy() - 5, getmaxx() - 5, 5);
    setcolor(YELLOW);
  //  setfillstyle(SOLID_FILL, CYAN);
 //   floodfill(30, 30, WHITE);
    setcolor(YELLOW);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 9);
    outtextxy(70, 200, "Welcome");
    getch();
}

void loading() {
    int i;

    // Clear the screen
    cleardevice();

    // Draw border only (no fill)
    setcolor(WHITE);
    rectangle(25, getmaxy() - 25, getmaxx() - 25, 25);
    rectangle(5, getmaxy() - 5, getmaxx() - 5, 5);

    setcolor(BROWN);
    settextstyle(1, 0, 4);
    outtextxy(160, 130, "Loading, please wait...");

    // Loading bar
    for (i = 50; i < 586; i += 5) {
	setcolor(RED);
	setfillstyle(SOLID_FILL, RED);
	bar(i + 1, 250, i + 5, 268);
	delay(50);
    }

    setcolor(BROWN);
    outtextxy(160, 330, "Loading Completed!");

    settextstyle(2, 0, 4);
    setcolor(WHITE);
    outtextxy(400, 420, "Press any key to continue...");

    getch();
}




