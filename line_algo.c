#include "line_algo.h"
#include <stdlib.h>
#include <math.h>

/**
 * line_algo.c
 * Implementasi DDA dan Bresenham Line Algorithm.
 * Topik: Line Drawing
 */

/* ------------------------------------------------------------------ */
/* DDA (Digital Differential Analyzer)                                  */
/* ------------------------------------------------------------------ */

/**
 * DDA: menghitung selisih Δx dan Δy, lalu menentukan jumlah langkah
 * (steps = max(|Δx|, |Δy|)). Setiap langkah menambahkan increment
 * float (1/steps) ke koordinat aktif.
 *
 * Kelebihan : sederhana, mudah dipahami.
 * Kekurangan: menggunakan floating-point (lebih lambat dari Bresenham).
 */
void draw_line_dda(Canvas *c,
                   int x0, int y0,
                   int x1, int y1,
                   RGB color) {
    if (!c) return;

    int dx = x1 - x0;
    int dy = y1 - y0;

    /* Jumlah langkah = sisi terpanjang (dominan) */
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    if (steps == 0) {
        /* Hanya satu titik */
        canvas_set_pixel(c, x0, y0, color);
        return;
    }

    float x_inc = (float)dx / (float)steps;
    float y_inc = (float)dy / (float)steps;

    float x = (float)x0;
    float y = (float)y0;

    for (int i = 0; i <= steps; i++) {
        canvas_set_pixel(c, (int)(x + 0.5f), (int)(y + 0.5f), color);
        x += x_inc;
        y += y_inc;
    }
}

/* ------------------------------------------------------------------ */
/* Bresenham Line Algorithm                                             */
/* ------------------------------------------------------------------ */

/**
 * Bresenham: hanya menggunakan operasi integer.
 * Ide dasar: accumulate error (decision variable) untuk menentukan
 * apakah langkah selanjutnya horizontal/vertikal atau diagonal.
 *
 * Implementasi ini menangani semua kuadran (8 arah) menggunakan
 * teknik refleksi (swap + negasi) untuk mereduksi ke kasus oktant 1.
 */
void draw_line_bresenham(Canvas *c,
                         int x0, int y0,
                         int x1, int y1,
                         RGB color) {
    if (!c) return;

    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    /* Arah langkah (+1 atau -1) */
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    /*
     * err: decision variable
     * Jika garis lebih landai (dx > dy): err bermula dari dx/2
     * Jika garis lebih curam (dy > dx): err bermula dari -dy/2
     */
    int err = dx - dy;

    while (1) {
        canvas_set_pixel(c, x0, y0, color);

        if (x0 == x1 && y0 == y1) break;

        int e2 = 2 * err;

        if (e2 > -dy) {
            err -= dy;
            x0  += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0  += sy;
        }
    }
}
