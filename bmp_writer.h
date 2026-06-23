#ifndef BMP_WRITER_H
#define BMP_WRITER_H

/**
 * bmp_writer.h
 * Menulis pixel buffer ke file BMP 24-bit (format standar Windows BMP).
 */

#include "color_convert.h"

/* ------------------------------------------------------------------ */
/* Struktur header BMP (packed, tidak ada padding dari compiler)        */
/* ------------------------------------------------------------------ */

#pragma pack(push, 1)

typedef struct {
    unsigned short bfType;          /* "BM" = 0x4D42                  */
    unsigned int   bfSize;          /* Ukuran file total (byte)         */
    unsigned short bfReserved1;     /* Harus 0                          */
    unsigned short bfReserved2;     /* Harus 0                          */
    unsigned int   bfOffBits;       /* Offset ke data pixel             */
} BMPFileHeader;

typedef struct {
    unsigned int   biSize;          /* Ukuran info header (40 byte)     */
    int            biWidth;         /* Lebar gambar (pixel)             */
    int            biHeight;        /* Tinggi gambar (pixel, + = bawah ke atas) */
    unsigned short biPlanes;        /* Harus 1                          */
    unsigned short biBitCount;      /* 24 (bit per pixel)               */
    unsigned int   biCompression;   /* 0 = BI_RGB (tidak dikompres)     */
    unsigned int   biSizeImage;     /* Ukuran data pixel (dapat 0)      */
    int            biXPelsPerMeter; /* Resolusi horizontal (dapat 0)    */
    int            biYPelsPerMeter; /* Resolusi vertikal (dapat 0)      */
    unsigned int   biClrUsed;       /* Jumlah warna di color table      */
    unsigned int   biClrImportant;  /* Warna penting (0 = semua)        */
} BMPInfoHeader;

#pragma pack(pop)

/* ------------------------------------------------------------------ */
/* Pixel buffer                                                         */
/* ------------------------------------------------------------------ */

/**
 * Canvas
 * Menyimpan lebar, tinggi, dan array pixel (RGB).
 */
typedef struct {
    int  width;
    int  height;
    RGB *pixels;   /* Array 1-D, indeks: y*width + x  */
} Canvas;

/**
 * canvas_create
 * Mengalokasikan canvas dengan lebar × tinggi pixel, latar belakang hitam.
 * Pemanggil wajib memanggil canvas_free() setelah selesai.
 */
Canvas *canvas_create(int width, int height);

/**
 * canvas_free
 * Membebaskan memori canvas.
 */
void canvas_free(Canvas *c);

/**
 * canvas_set_pixel
 * Mewarnai satu pixel di (x, y). Mengabaikan koordinat di luar canvas.
 */
void canvas_set_pixel(Canvas *c, int x, int y, RGB color);

/**
 * canvas_get_pixel
 * Mengembalikan warna pixel di (x, y). Mengembalikan hitam jika di luar canvas.
 */
RGB canvas_get_pixel(const Canvas *c, int x, int y);

/**
 * canvas_fill
 * Mengisi seluruh canvas dengan satu warna.
 */
void canvas_fill(Canvas *c, RGB color);

/**
 * bmp_write
 * Menyimpan canvas ke file BMP 24-bit.
 *
 * @param c        Canvas yang akan diekspor
 * @param filename Path/nama file tujuan (mis. "output/result.bmp")
 * @return         0 jika berhasil, -1 jika gagal
 */
int bmp_write(const Canvas *c, const char *filename);

#endif /* BMP_WRITER_H */
