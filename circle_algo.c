#include "circle_algo.h"
#include <stdlib.h>

/**
 * circle_algo.c
 * Implementasi Midpoint Circle Algorithm.
 * Topik: Curve
 *
 * Algoritma Midpoint Circle:
 *   - Mulai dari titik (0, r) di kuadran pertama.
 *   - Decision parameter awal: d = 1 - r
 *   - Jika d < 0  → pilih piksel timur,   d += 2x + 3
 *   - Jika d >= 0 → pilih piksel tenggara, d += 2x - 2y + 5
 *   - Plot 8 titik simetri setiap iterasi.
 */

/* Helper: gambar 8 titik simetri lingkaran */
static void plot_circle_points(Canvas *c, int cx, int cy,
                               int x, int y, RGB color) {
    canvas_set_pixel(c, cx + x, cy + y, color);
    canvas_set_pixel(c, cx - x, cy + y, color);
    canvas_set_pixel(c, cx + x, cy - y, color);
    canvas_set_pixel(c, cx - x, cy - y, color);
    canvas_set_pixel(c, cx + y, cy + x, color);
    canvas_set_pixel(c, cx - y, cy + x, color);
    canvas_set_pixel(c, cx + y, cy - x, color);
    canvas_set_pixel(c, cx - y, cy - x, color);
}

/* Helper: gambar garis horizontal untuk fill */
static void hline(Canvas *c, int x0, int x1, int y, RGB color) {
    if (x0 > x1) { int t = x0; x0 = x1; x1 = t; }
    for (int x = x0; x <= x1; x++) {
        canvas_set_pixel(c, x, y, color);
    }
}

/* ------------------------------------------------------------------ */
/* Midpoint Circle Algorithm                                            */
/* ------------------------------------------------------------------ */

void draw_circle_midpoint(Canvas *c, int cx, int cy, int radius, RGB color) {
    if (!c || radius < 0) return;

    int x = 0;
    int y = radius;
    int d = 1 - radius;    /* decision parameter awal */

    plot_circle_points(c, cx, cy, x, y, color);

    while (x < y) {
        if (d < 0) {
            /* Titik midpoint di dalam lingkaran → pilih E (x+1, y) */
            d += 2 * x + 3;
        } else {
            /* Titik midpoint di luar/pada lingkaran → pilih SE (x+1, y-1) */
            d += 2 * x - 2 * y + 5;
            y--;
        }
        x++;
        plot_circle_points(c, cx, cy, x, y, color);
    }
}

/* ------------------------------------------------------------------ */
/* Filled circle (scan-line dengan Midpoint Circle)                    */
/* ------------------------------------------------------------------ */

void fill_circle(Canvas *c, int cx, int cy, int radius, RGB color) {
    if (!c || radius < 0) return;

    int x = 0;
    int y = radius;
    int d = 1 - radius;

    /* Gambar garis horizontal melewati setiap pasangan titik simetri */
    hline(c, cx - y, cx + y, cy + x, color);
    hline(c, cx - y, cx + y, cy - x, color);
    hline(c, cx - x, cx + x, cy + y, color);
    hline(c, cx - x, cx + x, cy - y, color);

    while (x < y) {
        if (d < 0) {
            d += 2 * x + 3;
        } else {
            d += 2 * x - 2 * y + 5;
            y--;
        }
        x++;

        hline(c, cx - y, cx + y, cy + x, color);
        hline(c, cx - y, cx + y, cy - x, color);
        hline(c, cx - x, cx + x, cy + y, color);
        hline(c, cx - x, cx + x, cy - y, color);
    }
}
