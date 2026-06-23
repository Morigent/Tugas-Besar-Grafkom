#ifndef LINE_ALGO_H
#define LINE_ALGO_H

/**
 * line_algo.h
 * Algoritma rasterisasi garis:
 *   - DDA (Digital Differential Analyzer)
 *   - Bresenham Line Algorithm
 * Topik: Line Drawing
 */

#include "bmp_writer.h"
#include "color_convert.h"

/**
 * draw_line_dda
 * Menggambar garis dari (x0,y0) ke (x1,y1) menggunakan DDA.
 * DDA menggunakan floating-point increment setiap langkah.
 *
 * @param c      Canvas tujuan
 * @param x0,y0  Titik awal garis
 * @param x1,y1  Titik akhir garis
 * @param color  Warna garis
 */
void draw_line_dda(Canvas *c,
                   int x0, int y0,
                   int x1, int y1,
                   RGB color);

/**
 * draw_line_bresenham
 * Menggambar garis dari (x0,y0) ke (x1,y1) menggunakan Bresenham.
 * Bresenham menggunakan integer-only arithmetic (lebih efisien).
 *
 * @param c      Canvas tujuan
 * @param x0,y0  Titik awal garis
 * @param x1,y1  Titik akhir garis
 * @param color  Warna garis
 */
void draw_line_bresenham(Canvas *c,
                         int x0, int y0,
                         int x1, int y1,
                         RGB color);

#endif /* LINE_ALGO_H */
