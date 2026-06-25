/**
 * main.c
 * ======================================================================
 * Program Grafika Komputer — Integrasi Semua Modul
 * ======================================================================
 *
 * Fitur:
 *   1. Input user: radius, posisi tengah, jumlah garis radius,
 *                  ukuran clip window, nilai HSV
 *   2. Konversi HSV → RGB (manual, color_convert.c)
 *   3. Menggambar lingkaran dengan Midpoint Circle Algorithm
 *      (circle_algo.c) dan mewarnai dengan hasil konversi
 *   4. Menggambar garis-garis radius menggunakan Bresenham / DDA
 *      (line_algo.c)
 *   5. Clipping garis terhadap rectangular window menggunakan
 *      Cohen-Sutherland (clipping.c)
 *   6. Semua hasil ditulis ke buffer canvas → ekspor BMP
 *      (bmp_writer.c)
 *
 * Struktur output:
 *   output/result_full.bmp   : gambar tanpa clipping
 *   output/result_clipped.bmp: gambar dengan clipping window diterapkan
 *
 * Compile (GCC):
 *   gcc -o grafkom main.c bmp_writer.c circle_algo.c line_algo.c \
 *       clipping.c color_convert.c -lm
 * ======================================================================
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


/* Header modul */
#include "bmp_writer.h"
#include "circle_algo.h"
#include "clipping.h"
#include "color_convert.h"
#include "line_algo.h"


/* ------------------------------------------------------------------ */
/* Konstanta & konfigurasi default                                      */
/* ------------------------------------------------------------------ */

#define CANVAS_WIDTH_DEFAULT 800
#define CANVAS_HEIGHT_DEFAULT 800
#define OUTPUT_DIR "output"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static double my_sin(double x) {
    double pi = 3.14159265358979323846;
    double two_pi = 2.0 * pi;
    
    if (x < 0.0) {
        x = x - two_pi * (int)(x / two_pi) + two_pi;
    }
    if (x >= two_pi) {
        x = x - two_pi * (int)(x / two_pi);
    }
    
    if (x > pi) {
        x -= two_pi;
    }
    
    double x2 = x * x;
    double x3 = x2 * x;
    double x5 = x3 * x2;
    double x7 = x5 * x2;
    double x9 = x7 * x2;
    double x11 = x9 * x2;
    
    return x - x3 / 6.0 + x5 / 120.0 - x7 / 5040.0 + x9 / 362880.0 - x11 / 39916800.0;
}

static double my_cos(double x) {
    return my_sin(x + 3.14159265358979323846 / 2.0);
}

/* ------------------------------------------------------------------ */
/* Utilitas: gambar kotak tepi clipping window                          */
/* ------------------------------------------------------------------ */

static void draw_clip_window_border(Canvas *c, const ClipWindow *w, RGB color) {
  /* Empat sisi persegi panjang menggunakan Bresenham */
  draw_line_bresenham(c, w->xmin, w->ymin, w->xmax, w->ymin, color); /* atas */
  draw_line_bresenham(c, w->xmax, w->ymin, w->xmax, w->ymax, color); /* kanan */
  draw_line_bresenham(c, w->xmax, w->ymax, w->xmin, w->ymax, color); /* bawah */
  draw_line_bresenham(c, w->xmin, w->ymax, w->xmin, w->ymin, color); /* kiri */
}

/* ------------------------------------------------------------------ */
/* Gambar garis-garis radius (dekorasi) dengan DDA/Bresenham           */
/* dan Cohen-Sutherland clipping                                         */
/* ------------------------------------------------------------------ */

/**
 * draw_radius_lines
 * Menggambar n garis dari pusat lingkaran ke titik-titik pada
 * keliling lingkaran, dengan distribusi sudut merata (360°/n).
 *
 * Parameter:
 *   use_bresenham : 1 = Bresenham, 0 = DDA
 *   do_clip       : 1 = terapkan Cohen-Sutherland, 0 = tanpa clipping
 */
static void draw_radius_lines(Canvas *c, int cx, int cy, int radius,
                              int n_lines, RGB color, const ClipWindow *clip_w,
                              int use_bresenham, int do_clip) {
  if (n_lines <= 0)
    return;

  double angle_step = 2.0 * M_PI / (double)n_lines;

  for (int i = 0; i < n_lines; i++) {
    double angle = i * angle_step;

    /* Titik ujung garis pada keliling lingkaran */
    int ex = cx + (int)(radius * my_cos(angle));
    int ey = cy + (int)(radius * my_sin(angle));

    int x0 = cx, y0 = cy;
    int x1 = ex, y1 = ey;

    if (do_clip && clip_w) {
      /* Cohen-Sutherland: clip garis terhadap window */
      int visible = cohen_sutherland_clip(&x0, &y0, &x1, &y1, clip_w);
      if (!visible)
        continue; /* garis di luar window, lewati */
    }

    if (use_bresenham) {
      draw_line_bresenham(c, x0, y0, x1, y1, color);
    } else {
      draw_line_dda(c, x0, y0, x1, y1, color);
    }
  }
}

/* ------------------------------------------------------------------ */
/* Input helper                                                          */
/* ------------------------------------------------------------------ */

static void clear_input_buffer(void) {
  int ch;
  while ((ch = getchar()) != '\n' && ch != EOF)
    ;
}

static int read_int(const char *prompt, int default_val) {
  printf("%s [default: %d]: ", prompt, default_val);
  char buf[64];
  if (fgets(buf, sizeof(buf), stdin) == NULL || buf[0] == '\n') {
    return default_val;
  }
  int val;
  if (sscanf(buf, "%d", &val) == 1)
    return val;
  return default_val;
}

static float read_float(const char *prompt, float default_val) {
  printf("%s [default: %.2f]: ", prompt, default_val);
  char buf[64];
  if (fgets(buf, sizeof(buf), stdin) == NULL || buf[0] == '\n') {
    return default_val;
  }
  float val;
  if (sscanf(buf, "%f", &val) == 1)
    return val;
  return default_val;
}

/* ------------------------------------------------------------------ */
/* Pastikan direktori output ada (portable)                             */
/* ------------------------------------------------------------------ */

static void ensure_output_dir(void) {
#ifdef _WIN32
  system("if not exist \"" OUTPUT_DIR "\" mkdir \"" OUTPUT_DIR "\"");
#else
  system("mkdir -p " OUTPUT_DIR);
#endif
}

/* ------------------------------------------------------------------ */
/* Cetak ringkasan konfigurasi                                          */
/* ------------------------------------------------------------------ */

static void print_config(int cx, int cy, int radius, int n_lines,
                         const ClipWindow *cw, HSV hsv, RGB rgb, int canvas_w,
                         int canvas_h) {
  printf("\n=======================================================\n");
  printf("  Konfigurasi Program Grafika Komputer\n");
  printf("=======================================================\n");
  printf("  Canvas          : %d x %d pixel\n", canvas_w, canvas_h);
  printf("  Pusat lingkaran : (%d, %d)\n", cx, cy);
  printf("  Radius          : %d pixel\n", radius);
  printf("  Jumlah garis    : %d\n", n_lines);
  printf("  Clip Window     : (%d,%d) – (%d,%d)\n", cw->xmin, cw->ymin,
         cw->xmax, cw->ymax);
  printf("  HSV Input       : H=%.1f°  S=%.2f  V=%.2f\n", hsv.h, hsv.s, hsv.v);
  printf("  RGB Hasil       : R=%3d  G=%3d  B=%3d\n", rgb.r, rgb.g, rgb.b);
  printf("=======================================================\n\n");
}

/* ------------------------------------------------------------------ */
/* Gambar latar grid halus (dekorasi)                                   */
/* ------------------------------------------------------------------ */

static void draw_background_grid(Canvas *c, int spacing) {
  RGB grid_color = {20, 20, 30}; /* warna sangat gelap */
  for (int x = 0; x < c->width; x += spacing) {
    for (int y = 0; y < c->height; y++) {
      canvas_set_pixel(c, x, y, grid_color);
    }
  }
  for (int y = 0; y < c->height; y += spacing) {
    for (int x = 0; x < c->width; x++) {
      canvas_set_pixel(c, x, y, grid_color);
    }
  }
}

/* ------------------------------------------------------------------ */
/* main                                                                  */
/* ------------------------------------------------------------------ */

int main(void) {
  printf("=======================================================\n");
  printf("  Program Grafika Komputer\n");
  printf("  Modul: Circle, Line, Clipping, Color Space\n");
  printf("=======================================================\n");
  printf("Tekan Enter untuk menggunakan nilai default.\n\n");

  /* ---- Input dimensi canvas ---- */
  int canvas_w = read_int("Lebar canvas (pixel)", CANVAS_WIDTH_DEFAULT);
  int canvas_h = read_int("Tinggi canvas (pixel)", CANVAS_HEIGHT_DEFAULT);
  if (canvas_w < 50)
    canvas_w = 50;
  if (canvas_h < 50)
    canvas_h = 50;

  /* ---- Input pusat dan radius lingkaran ---- */
  int cx = read_int("Koordinat X pusat lingkaran", canvas_w / 2);
  int cy = read_int("Koordinat Y pusat lingkaran", canvas_h / 2);
  int radius = read_int("Radius lingkaran (pixel)", canvas_w / 4);
  if (radius < 1)
    radius = 1;

  /* ---- Input jumlah garis radius ---- */
  int n_lines = read_int("Jumlah garis radius/dekorasi", 12);
  if (n_lines < 0)
    n_lines = 0;

  /* ---- Input ukuran clip window ---- */
  printf("\n  -- Clip Window (koordinat pada canvas) --\n");
  int clip_xmin = read_int("  xmin clip window", cx - radius + radius / 4);
  int clip_ymin = read_int("  ymin clip window", cy - radius + radius / 4);
  int clip_xmax = read_int("  xmax clip window", cx + radius - radius / 4);
  int clip_ymax = read_int("  ymax clip window", cy + radius - radius / 4);

  /* Pastikan xmin < xmax dan ymin < ymax */
  if (clip_xmin > clip_xmax) {
    int t = clip_xmin;
    clip_xmin = clip_xmax;
    clip_xmax = t;
  }
  if (clip_ymin > clip_ymax) {
    int t = clip_ymin;
    clip_ymin = clip_ymax;
    clip_ymax = t;
  }

  ClipWindow cw;
  cw.xmin = clip_xmin;
  cw.ymin = clip_ymin;
  cw.xmax = clip_xmax;
  cw.ymax = clip_ymax;

  /* ---- Input nilai HSV ---- */
  printf("\n  -- Nilai HSV (warna lingkaran) --\n");
  HSV hsv;
  hsv.h = read_float("  H (Hue: 0–360)", 210.0f);
  hsv.s = read_float("  S (Saturation: 0–1)", 0.85f);
  hsv.v = read_float("  V (Value: 0–1)", 0.95f);

  /* Clamp nilai HSV */
  if (hsv.h < 0.0f)
    hsv.h = 0.0f;
  if (hsv.h > 360.0f)
    hsv.h = 360.0f;
  if (hsv.s < 0.0f)
    hsv.s = 0.0f;
  if (hsv.s > 1.0f)
    hsv.s = 1.0f;
  if (hsv.v < 0.0f)
    hsv.v = 0.0f;
  if (hsv.v > 1.0f)
    hsv.v = 1.0f;

  /* ================================================================ */
  /* Konversi HSV → RGB                                               */
  /* ================================================================ */
  RGB main_color = hsv_to_rgb(hsv);

  /* Warna turunan untuk variasi visual */
  HSV hsv_line, hsv_bg, hsv_clip, hsv_fill;
  
  float h_line = hsv.h + 30.0f;
  if (h_line >= 360.0f) h_line -= 360.0f;
  hsv_line.h = h_line;
  hsv_line.s = hsv.s * 0.7f;
  hsv_line.v = 1.0f;

  float h_bg = hsv.h + 180.0f;
  if (h_bg >= 360.0f) h_bg -= 360.0f;
  hsv_bg.h   = h_bg;
  hsv_bg.s   = 0.3f;
  hsv_bg.v   = 0.12f;

  float h_clip = hsv.h + 60.0f;
  if (h_clip >= 360.0f) h_clip -= 360.0f;
  hsv_clip.h = h_clip;
  hsv_clip.s = 0.9f;
  hsv_clip.v = 1.0f;

  hsv_fill.h = hsv.h;
  hsv_fill.s = hsv.s * 0.4f;
  hsv_fill.v = hsv.v * 0.3f;

  RGB line_color  = hsv_to_rgb(hsv_line);
  RGB bg_color    = hsv_to_rgb(hsv_bg);
  RGB clip_border = hsv_to_rgb(hsv_clip);
  RGB fill_color  = hsv_to_rgb(hsv_fill);
  RGB white;
  white.r = 255; white.g = 255; white.b = 255;

  /* Cetak ringkasan */
  print_config(cx, cy, radius, n_lines, &cw, hsv, main_color, canvas_w,
               canvas_h);

  ensure_output_dir();

  /* ---- Buat timestamp untuk nama file unik ---- */
  char fname_full[128], fname_clipped[128];
  {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char ts[32];
    strftime(ts, sizeof(ts), "%Y%m%d_%H%M%S", t);
    snprintf(fname_full, sizeof(fname_full), OUTPUT_DIR "/result_full_%s.bmp",
             ts);
    snprintf(fname_clipped, sizeof(fname_clipped),
             OUTPUT_DIR "/result_clipped_%s.bmp", ts);
  }

  /* ================================================================ */
  /* Gambar 1: Tanpa Clipping (result_full.bmp)                       */
  /* ================================================================ */
  printf("[1/2] Menggambar %s ...\n", fname_full);

  Canvas *canvas_full = canvas_create(canvas_w, canvas_h);
  if (!canvas_full) {
    fprintf(stderr, "Gagal mengalokasikan canvas!\n");
    return 1;
  }

  /* Latar belakang */
  canvas_fill(canvas_full, bg_color);
  draw_background_grid(canvas_full, 40);

  /* Filled circle (warna redup) */
  fill_circle(canvas_full, cx, cy, radius, fill_color);

  /* Garis-garis radius (Bresenham, tanpa clipping) */
  draw_radius_lines(canvas_full, cx, cy, radius, n_lines, line_color, &cw,
                    1 /*bresenham*/, 0 /*no clip*/);

  /* Lingkaran outline utama (Midpoint Circle) */
  draw_circle_midpoint(canvas_full, cx, cy, radius, main_color);
  draw_circle_midpoint(canvas_full, cx, cy, radius - 2,
                       main_color); /* tebal 2px */

  /* Titik pusat */
  for (int dy2 = -3; dy2 <= 3; dy2++)
    for (int dx2 = -3; dx2 <= 3; dx2++)
      canvas_set_pixel(canvas_full, cx + dx2, cy + dy2, white);

  /* Border clip window (ditampilkan tapi tidak di-clip) */
  draw_clip_window_border(canvas_full, &cw, clip_border);

  bmp_write(canvas_full, fname_full);
  canvas_free(canvas_full);

  /* ================================================================ */
  /* Gambar 2: Dengan Clipping (result_clipped.bmp)                   */
  /* ================================================================ */
  printf("[2/2] Menggambar %s ...\n", fname_clipped);

  Canvas *canvas_clip = canvas_create(canvas_w, canvas_h);
  if (!canvas_clip) {
    fprintf(stderr, "Gagal mengalokasikan canvas!\n");
    return 1;
  }

  /* Latar belakang */
  canvas_fill(canvas_clip, bg_color);
  draw_background_grid(canvas_clip, 40);

  /* Filled circle */
  fill_circle(canvas_clip, cx, cy, radius, fill_color);

  /* Garis-garis radius (DDA, DENGAN Cohen-Sutherland clipping) */
  draw_radius_lines(canvas_clip, cx, cy, radius, n_lines, line_color, &cw,
                    0 /*dda*/, 1 /*clip*/);

  /* Lingkaran outline (Midpoint Circle) */
  draw_circle_midpoint(canvas_clip, cx, cy, radius, main_color);
  draw_circle_midpoint(canvas_clip, cx, cy, radius - 2, main_color);

  /* Titik pusat */
  for (int dy2 = -3; dy2 <= 3; dy2++)
    for (int dx2 = -3; dx2 <= 3; dx2++)
      canvas_set_pixel(canvas_clip, cx + dx2, cy + dy2, white);

  /* Border clip window (lebih tebal) */
  for (int t = 0; t < 3; t++) {
    ClipWindow cw_t;
    cw_t.xmin = cw.xmin - t; cw_t.ymin = cw.ymin - t;
    cw_t.xmax = cw.xmax + t; cw_t.ymax = cw.ymax + t;
    draw_clip_window_border(canvas_clip, &cw_t, clip_border);
  }

  bmp_write(canvas_clip, fname_clipped);
  canvas_free(canvas_clip);

  /* ================================================================ */
  /* Selesai                                                           */
  /* ================================================================ */
  printf("\n=======================================================\n");
  printf("  Selesai! File tersimpan di folder '%s/':\n", OUTPUT_DIR);
  printf("    %s\n", fname_full);
  printf("    %s\n", fname_clipped);
  printf("=======================================================\n");

  return 0;
}
