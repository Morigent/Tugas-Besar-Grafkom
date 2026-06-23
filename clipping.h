#ifndef CLIPPING_H
#define CLIPPING_H

/**
 * clipping.h
 * Clipping garis terhadap rectangular window menggunakan
 * Cohen-Sutherland Algorithm.
 * Topik: Clipping
 */

/* ------------------------------------------------------------------ */
/* Region Code (bit flags)                                              */
/* ------------------------------------------------------------------ */

/*
 *        |         |
 *  1001  |  0001   |  0000  ← (typo convention: INSIDE=0000)
 *        |         |
 * -------+---------+------
 *        |         |
 *  1010  |  0000   |  0010
 *        | INSIDE  |
 * -------+---------+------
 *        |         |
 *  0110  |  0100   |  0110 ← dst
 *        |         |
 */

#define RC_INSIDE 0   /* 0000 */
#define RC_LEFT   1   /* 0001 */
#define RC_RIGHT  2   /* 0010 */
#define RC_BOTTOM 4   /* 0100 */
#define RC_TOP    8   /* 1000 */

/**
 * ClipWindow
 * Mendefinisikan batas rectangular clipping window.
 * Asumsi: xmin < xmax, ymin < ymax.
 * Koordinat dalam sistem canvas (y bertambah ke bawah).
 */
typedef struct {
    int xmin;
    int ymin;
    int xmax;
    int ymax;
} ClipWindow;

/**
 * cohen_sutherland_clip
 * Melakukan clipping garis (x0,y0)→(x1,y1) terhadap ClipWindow.
 *
 * @param x0,y0  Titik awal garis (akan dimodifikasi jika di-clip)
 * @param x1,y1  Titik akhir garis (akan dimodifikasi jika di-clip)
 * @param w      Rectangular clipping window
 * @return       1 jika garis (sebagian/seluruhnya) terlihat,
 *               0 jika garis sepenuhnya di luar window (dibuang)
 */
int cohen_sutherland_clip(int *x0, int *y0,
                          int *x1, int *y1,
                          const ClipWindow *w);

/**
 * compute_region_code
 * Menghitung region code untuk titik (x, y) terhadap window w.
 * Fungsi ini diekspor agar dapat diuji secara mandiri.
 */
int compute_region_code(int x, int y, const ClipWindow *w);

#endif /* CLIPPING_H */
