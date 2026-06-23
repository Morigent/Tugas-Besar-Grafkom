#ifndef COLOR_CONVERT_H
#define COLOR_CONVERT_H

/**
 * color_convert.h
 * Konversi warna HSV → RGB secara manual (tanpa library).
 * Topik: Color Space
 */

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} RGB;

typedef struct {
    float h; /* Hue:        0.0 – 360.0 */
    float s; /* Saturation: 0.0 – 1.0   */
    float v; /* Value:      0.0 – 1.0   */
} HSV;

/**
 * hsv_to_rgb
 * Mengkonversi nilai HSV ke RGB.
 * Algoritma: sektor 60°, interpolasi linear antar komponen.
 *
 * @param hsv  Nilai HSV yang akan dikonversi
 * @return     Nilai RGB hasil konversi (tiap komponen 0–255)
 */
RGB hsv_to_rgb(HSV hsv);

/**
 * print_rgb
 * Menampilkan nilai RGB ke stdout (untuk debug).
 */
void print_rgb(RGB rgb);

#endif /* COLOR_CONVERT_H */
