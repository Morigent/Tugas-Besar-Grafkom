#include "color_convert.h"
#include <stdio.h>
#include <math.h>

/**
 * color_convert.c
 * Implementasi konversi HSV → RGB secara manual.
 * Topik: Color Space
 *
 * Rumus:
 *   C  = V × S               (chroma)
 *   X  = C × (1 – |H/60 mod 2 – 1|)
 *   m  = V – C
 *   (R1,G1,B1) bergantung pada sektor H
 *   R  = (R1 + m) × 255
 */

RGB hsv_to_rgb(HSV hsv) {
    RGB rgb;
    float h = hsv.h;
    float s = hsv.s;
    float v = hsv.v;

    /* Pastikan H dalam [0, 360) */
    while (h >= 360.0f) h -= 360.0f;
    while (h <   0.0f)  h += 360.0f;

    /* Kasus khusus: saturation = 0 → abu-abu */
    if (s <= 0.0f) {
        unsigned char grey = (unsigned char)(v * 255.0f);
        rgb.r = grey;
        rgb.g = grey;
        rgb.b = grey;
        return rgb;
    }

    float C  = v * s;                          /* Chroma */
    float Hp = h / 60.0f;                      /* H' (sektor) */
    float X  = C * (1.0f - fabsf(fmodf(Hp, 2.0f) - 1.0f));
    float m  = v - C;

    float r1 = 0.0f, g1 = 0.0f, b1 = 0.0f;

    int sector = (int)Hp;
    switch (sector) {
        case 0: r1 = C; g1 = X; b1 = 0; break;  /* 0° – 60°   */
        case 1: r1 = X; g1 = C; b1 = 0; break;  /* 60° – 120° */
        case 2: r1 = 0; g1 = C; b1 = X; break;  /* 120° – 180°*/
        case 3: r1 = 0; g1 = X; b1 = C; break;  /* 180° – 240°*/
        case 4: r1 = X; g1 = 0; b1 = C; break;  /* 240° – 300°*/
        case 5: r1 = C; g1 = 0; b1 = X; break;  /* 300° – 360°*/
        default: r1 = 0; g1 = 0; b1 = 0; break;
    }

    rgb.r = (unsigned char)((r1 + m) * 255.0f);
    rgb.g = (unsigned char)((g1 + m) * 255.0f);
    rgb.b = (unsigned char)((b1 + m) * 255.0f);

    return rgb;
}

void print_rgb(RGB rgb) {
    printf("RGB(%3d, %3d, %3d)\n", rgb.r, rgb.g, rgb.b);
}
