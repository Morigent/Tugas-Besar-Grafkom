#ifndef CIRCLE_ALGO_H
#define CIRCLE_ALGO_H

/**
 * circle_algo.h
 * Menggambar lingkaran menggunakan Midpoint Circle Algorithm.
 * Topik: Curve
 */

#include "bmp_writer.h"
#include "color_convert.h"

/**
 * draw_circle_midpoint
 * Menggambar lingkaran menggunakan Midpoint Circle Algorithm.
 * Memanfaatkan simetri 8 titik untuk efisiensi.
 *
 * @param c      Canvas tujuan
 * @param cx     Koordinat X pusat lingkaran
 * @param cy     Koordinat Y pusat lingkaran
 * @param radius Jari-jari lingkaran (dalam pixel)
 * @param color  Warna garis lingkaran
 */
void draw_circle_midpoint(Canvas *c, int cx, int cy, int radius, RGB color);

/**
 * fill_circle
 * Mengisi lingkaran (filled) menggunakan metode scan-line berbasis
 * Midpoint Circle Algorithm.
 *
 * @param c      Canvas tujuan
 * @param cx     Koordinat X pusat
 * @param cy     Koordinat Y pusat
 * @param radius Jari-jari
 * @param color  Warna isian
 */
void fill_circle(Canvas *c, int cx, int cy, int radius, RGB color);

#endif /* CIRCLE_ALGO_H */
