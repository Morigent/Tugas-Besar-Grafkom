#include "bmp_writer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * bmp_writer.c
 * Implementasi pixel buffer (Canvas) dan ekspor ke file BMP 24-bit.
 *
 * Format BMP 24-bit:
 *   - File header  : 14 byte
 *   - Info header  : 40 byte
 *   - Data pixel   : setiap baris di-padding ke kelipatan 4 byte
 *   - Urutan warna : BGR (bukan RGB!)
 *   - Arah baris   : bawah ke atas (biHeight positif)
 */

/* ------------------------------------------------------------------ */
/* Canvas                                                               */
/* ------------------------------------------------------------------ */

Canvas *canvas_create(int width, int height) {
    if (width <= 0 || height <= 0) return NULL;
    /* Cegah overflow integer pada perkalian width * height & batas memori wajar */
    if (width > 10000 || height > 10000) return NULL;

    Canvas *c = (Canvas *)malloc(sizeof(Canvas));
    if (!c) return NULL;

    c->width  = width;
    c->height = height;
    c->pixels = (RGB *)calloc(width * height, sizeof(RGB));
    if (!c->pixels) {
        free(c);
        return NULL;
    }
    return c;
}

void canvas_free(Canvas *c) {
    if (!c) return;
    free(c->pixels);
    free(c);
}

void canvas_set_pixel(Canvas *c, int x, int y, RGB color) {
    if (!c) return;
    if (x < 0 || x >= c->width || y < 0 || y >= c->height) return;
    c->pixels[y * c->width + x] = color;
}

RGB canvas_get_pixel(const Canvas *c, int x, int y) {
    RGB black = {0, 0, 0};
    if (!c) return black;
    if (x < 0 || x >= c->width || y < 0 || y >= c->height) return black;
    return c->pixels[y * c->width + x];
}

void canvas_fill(Canvas *c, RGB color) {
    if (!c) return;
    int total = c->width * c->height;
    for (int i = 0; i < total; i++) {
        c->pixels[i] = color;
    }
}

/* ------------------------------------------------------------------ */
/* BMP writer                                                           */
/* ------------------------------------------------------------------ */

int bmp_write(const Canvas *c, const char *filename) {
    if (!c || !filename) return -1;

    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "[bmp_write] Gagal membuka file: %s\n", filename);
        return -1;
    }

    int width  = c->width;
    int height = c->height;

    /* Setiap baris di-padding ke kelipatan 4 byte (format BMP) */
    int row_size    = (width * 3 + 3) & ~3;  /* bulatkan ke atas ke kelipatan 4 */
    int pixel_data  = row_size * height;
    int file_size   = 14 + 40 + pixel_data;

    /* ---- File Header (14 byte) ---- */
    BMPFileHeader fh;
    fh.bfType      = 0x4D42;        /* "BM" */
    fh.bfSize      = (unsigned int)file_size;
    fh.bfReserved1 = 0;
    fh.bfReserved2 = 0;
    fh.bfOffBits   = 14 + 40;       /* langsung ke data pixel */

    /* ---- Info Header (40 byte) ---- */
    BMPInfoHeader ih;
    ih.biSize          = 40;
    ih.biWidth         = width;
    ih.biHeight        = height;    /* positif → baris disimpan bawah-ke-atas */
    ih.biPlanes        = 1;
    ih.biBitCount      = 24;
    ih.biCompression   = 0;
    ih.biSizeImage     = (unsigned int)pixel_data;
    ih.biXPelsPerMeter = 0;
    ih.biYPelsPerMeter = 0;
    ih.biClrUsed       = 0;
    ih.biClrImportant  = 0;

    fwrite(&fh, sizeof(BMPFileHeader), 1, fp);
    fwrite(&ih, sizeof(BMPInfoHeader), 1, fp);

    /* ---- Data Pixel: dari baris paling bawah (y=height-1) ke atas (y=0) ---- */
    unsigned char *row_buf = (unsigned char *)calloc(row_size, 1);
    if (!row_buf) {
        fclose(fp);
        return -1;
    }

    for (int y = height - 1; y >= 0; y--) {
        memset(row_buf, 0, row_size);   /* bersihkan padding di akhir baris */
        for (int x = 0; x < width; x++) {
            RGB px = c->pixels[y * width + x];
            /* BMP menyimpan dalam urutan BGR */
            row_buf[x * 3 + 0] = px.b;
            row_buf[x * 3 + 1] = px.g;
            row_buf[x * 3 + 2] = px.r;
        }
        fwrite(row_buf, 1, row_size, fp);
    }

    free(row_buf);
    fclose(fp);

    printf("[bmp_write] File berhasil disimpan: %s (%d x %d px)\n",
           filename, width, height);
    return 0;
}
