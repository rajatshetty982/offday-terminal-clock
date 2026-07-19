#define _DEFAULT_SOURCE
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define WIDTH 60
#define HEIGHT 28
#define PI M_PI
#define RADIUS 11

void print_clock_circle(long epoch);
void draw_hand(char canvas[HEIGHT][WIDTH], int center_x, int center_y,
			   double angle, int hand_len, float width_scaling, char character);
void hide_cursor();
void clear_terminal(void);
void sleep_for(unsigned int seconds);

int main() {
	if ((HEIGHT / 2) - RADIUS < 0) {
		printf("Abort::Radius bigger than half of the screen::Height\n");
		return -1;
	}
	if ((WIDTH / 2 + 1) - RADIUS < 0) {
		printf("Abort::Radius bigger than half of the screen::Width\n");
		return -1;
	}

	hide_cursor();
	clear_terminal();
	while (1) {
		long epoch = time(NULL);
		clear_terminal();
		print_clock_circle(epoch);
		sleep_for(1);
	}
	return 0;
}

// to draw lines outwards
void draw_hand(char canvas[HEIGHT][WIDTH], int center_x, int center_y,
			   double angle, int hand_len, float width_scaling,
			   char character) {
	for (int r = 1; r <= hand_len; r++) {
		int x = (int)(center_x + round(r * width_scaling * cos(angle)));
		int y = (int)(center_y + round(r * sin(angle)));

		if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
			// overlap defense: hands overwrite background markers, but
			// second hand ('s') can overwrite minute ('m') and hour ('h').
			if (canvas[y][x] == ' ' || canvas[y][x] == '.' ||
				(character == 'M' && canvas[y][x] == 'H') ||
				(character == 'S' && (canvas[y][x] == 'H' || canvas[y][x] == 'M'))) {
				canvas[y][x] = character;
			}
		}
	}
}

void print_clock_circle(long epoch) {
	char canvas[HEIGHT][WIDTH];
	int center_y =
		HEIGHT / 2 - 1; // shifting up slightly to make room for text readout
	int center_x = WIDTH / 2;
	int radius = RADIUS;
	float width_scaling = 2.1f;

	struct winsize w;
	ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
	int current_term_width = (w.ws_col > 0) ? w.ws_col : 80;
	int h_pad = (current_term_width - WIDTH) / 2;
	if (h_pad < 0) h_pad = 0;

	memset(canvas, ' ', sizeof(canvas));

	// local time conversion
	time_t raw_time = (time_t)epoch;
	struct tm *lt = localtime(&raw_time);
	int hour = lt->tm_hour;
	int min = lt->tm_min;
	int sec = lt->tm_sec;
	int mday = lt->tm_mday;

	// outer dial rim circular path
	for (int i = 0; i < 360; i++) {
		double angle = i * PI / 180.0;
		int x = (int)(center_x + round(radius * width_scaling * cos(angle)));
		int y = (int)(center_y + round(radius * sin(angle)));

		if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
			canvas[y][x] = '.';
		}
	}

	// time tracking vector computations
	double sec_angle = ((sec / 60.0) * 2.0 * PI) - (PI / 2.0);
	double min_angle = ((min / 60.0) * 2.0 * PI) - (PI / 2.0);
	double hour_angle =
		((((double)(hour % 12) + (min / 60.0)) / 12.0) * 2.0 * PI) - (PI / 2.0);

	// draw hands: hour (shortest) -> minute -> second (longest)
	draw_hand(canvas, center_x, center_y, hour_angle, (int)(radius * 0.50),
		   width_scaling, 'H');
	draw_hand(canvas, center_x, center_y, min_angle, (int)(radius * 0.75),
		   width_scaling, 'M');
	draw_hand(canvas, center_x, center_y, sec_angle, (int)(radius * 0.90),
		   width_scaling, 'S');

	// foreground layer overlapping boundary labels & rolex date magnifier window
	// 12 O'Clock
	canvas[center_y - radius][center_x] = '1';
	canvas[center_y - radius][center_x + 1] = '2';

	// 3 O'Clock
	int x_3 = center_x + (int)radius * width_scaling;
	canvas[center_y][x_3] = '3';

	// 6 O'Clock
	canvas[center_y + radius][center_x] = '6';

	// 9 O'Clock
	int x_9 = center_x - (int)round(radius * width_scaling);
	if (x_9 >= 0)
		canvas[center_y][x_9] = '9';

	// "framed magnifying" calendar slot ""
	int x_date_start = center_x + (int)round(radius * width_scaling) - 7;
	if (x_date_start + 5 < WIDTH) {
		canvas[center_y][x_date_start] = '[';
		canvas[center_y][x_date_start + 1] = ' ';
		canvas[center_y][x_date_start + 2] = (mday / 10) + '0'; // Tens digit
		canvas[center_y][x_date_start + 3] = (mday % 10) + '0'; // Ones digit
		canvas[center_y][x_date_start + 4] = ' ';
		canvas[center_y][x_date_start + 5] = ']';
	}

	// center pin
	canvas[center_y][center_x] = 'o';

	for (int y = 0; y < HEIGHT - 3; y++) {
		printf("%*s", h_pad, "");
		for (int x = 0; x < WIDTH; x++) {
			putchar(canvas[y][x]);
		}
		putchar('\n');
	}

	printf("%*sA DUMB WATCH MADE JUST FOR FUN\n", h_pad + (WIDTH / 2) - 15, "");
	printf("%*sVERIFICATION: %02d:%02d:%02d\n\n", h_pad + (WIDTH / 2) - 11, "", hour, min,
		sec);
}

void hide_cursor() { printf("\x1B[?25l"); }
void clear_terminal(void) {
	printf("\x1B[2J\x1B[H");
	fflush(stdout);
}

void sleep_for(unsigned int seconds) { sleep(seconds); }
