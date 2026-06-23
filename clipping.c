#include "clipping.h"

/**
 * clipping.c
 * Implementasi Cohen-Sutherland Line Clipping Algorithm.
 * Topik: Clipping
 *
 * Langkah utama:
 *   1. Hitung region code (RC) untuk kedua titik ujung garis.
 *   2. Jika AND(RC0, RC1) != 0  → garis sepenuhnya di luar (trivial reject).
 *   3. Jika OR(RC0, RC1)  == 0  → garis sepenuhnya di dalam (trivial accept).
 *   4. Jika tidak:
 *        a. Pilih titik di luar window (RC != 0).
 *        b. Hitung titik potong dengan tepi window yang relevan.
 *        c. Ganti titik luar dengan titik potong.
 *        d. Ulangi.
 */

/* ------------------------------------------------------------------ */
/* Region Code                                                           */
/* ------------------------------------------------------------------ */

int compute_region_code(int x, int y, const ClipWindow *w) {
    int code = RC_INSIDE;

    if      (x < w->xmin) code |= RC_LEFT;
    else if (x > w->xmax) code |= RC_RIGHT;

    /*
     * Perhatian: di sistem koordinat canvas (y bertambah ke bawah),
     * ymin adalah tepi ATAS layar, ymax adalah tepi BAWAH.
     * Definisi RC_BOTTOM dan RC_TOP disesuaikan agar konsisten dengan
     * konvensi matematika (y naik ke atas) yang dipakai rumus interseksi.
     */
    if      (y < w->ymin) code |= RC_BOTTOM;
    else if (y > w->ymax) code |= RC_TOP;

    return code;
}

/* ------------------------------------------------------------------ */
/* Cohen-Sutherland Clip                                                */
/* ------------------------------------------------------------------ */

int cohen_sutherland_clip(int *x0, int *y0,
                          int *x1, int *y1,
                          const ClipWindow *w) {
    if (!x0 || !y0 || !x1 || !y1 || !w) return 0;

    int rc0 = compute_region_code(*x0, *y0, w);
    int rc1 = compute_region_code(*x1, *y1, w);

    while (1) {

        /* ---- Trivial Accept: kedua titik di dalam window ---- */
        if ((rc0 | rc1) == RC_INSIDE) {
            return 1;
        }

        /* ---- Trivial Reject: garis pasti di luar window ---- */
        if (rc0 & rc1) {
            return 0;
        }

        /*
         * ---- Partial case: potong garis dengan tepi window ----
         * Pilih titik yang berada di luar (rc_out != 0).
         */
        int rc_out = rc0 ? rc0 : rc1;

        int x_new = 0, y_new = 0;

        /*
         * Rumus titik potong garis dengan tepi vertikal/horizontal:
         *   Δx = x1 - x0,  Δy = y1 - y0
         *   Tepi kiri/kanan  : x_new = xmin/xmax
         *                      y_new = y0 + Δy * (x_new - x0) / Δx
         *   Tepi bawah/atas  : y_new = ymin/ymax
         *                      x_new = x0 + Δx * (y_new - y0) / Δy
         */
        int dx = *x1 - *x0;
        int dy = *y1 - *y0;

        if (rc_out & RC_TOP) {
            /* Titik di atas ymax */
            y_new = w->ymax;
            x_new = (dy != 0) ? (*x0 + dx * (w->ymax - *y0) / dy) : *x0;
        } else if (rc_out & RC_BOTTOM) {
            /* Titik di bawah ymin */
            y_new = w->ymin;
            x_new = (dy != 0) ? (*x0 + dx * (w->ymin - *y0) / dy) : *x0;
        } else if (rc_out & RC_RIGHT) {
            /* Titik di kanan xmax */
            x_new = w->xmax;
            y_new = (dx != 0) ? (*y0 + dy * (w->xmax - *x0) / dx) : *y0;
        } else if (rc_out & RC_LEFT) {
            /* Titik di kiri xmin */
            x_new = w->xmin;
            y_new = (dx != 0) ? (*y0 + dy * (w->xmin - *x0) / dx) : *y0;
        }

        /* Perbarui titik yang di-clip */
        if (rc_out == rc0) {
            *x0 = x_new;
            *y0 = y_new;
            rc0 = compute_region_code(*x0, *y0, w);
        } else {
            *x1 = x_new;
            *y1 = y_new;
            rc1 = compute_region_code(*x1, *y1, w);
        }
    }
}
