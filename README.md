# Program Grafika Komputer

Program C untuk mata kuliah Grafika Komputer yang mengimplementasikan:

| Topik | Modul | Algoritma |
|---|---|---|
| **Curve** | `circle_algo.c` | Midpoint Circle Algorithm |
| **Line Drawing** | `line_algo.c` | Bresenham & DDA |
| **Clipping** | `clipping.c` | Cohen-Sutherland |
| **Color Space** | `color_convert.c` | HSV → RGB (manual) |
| **Output** | `bmp_writer.c` | BMP 24-bit writer |

---

## Struktur Project

```
project/
├── main.c              ← Integrasi semua modul + input user
├── bmp_writer.c/h      ← BMP header, pixel buffer, ekspor file
├── circle_algo.c/h     ← Midpoint Circle Algorithm
├── line_algo.c/h       ← Bresenham & DDA
├── clipping.c/h        ← Cohen-Sutherland Clipping
├── color_convert.c/h   ← Konversi HSV → RGB manual
├── build.bat           ← Script compile Windows (klik 2x)
├── Makefile            ← Untuk Linux/Mac/MSYS2
└── output/             ← Hasil .bmp disimpan di sini
    ├── result_full.bmp     ← Tanpa clipping (Bresenham)
    └── result_clipped.bmp  ← Dengan Cohen-Sutherland (DDA)
```

---

## Cara Compile & Run

### Windows (MinGW/MSYS2)
```
build.bat
```
atau manual:
```bash
gcc -Wall -std=c99 -O2 main.c bmp_writer.c circle_algo.c line_algo.c clipping.c color_convert.c -o grafkom.exe -lm
grafkom.exe
```

### Linux / Mac
```bash
make run
```
atau:
```bash
gcc -Wall -std=c99 -O2 main.c bmp_writer.c circle_algo.c line_algo.c clipping.c color_convert.c -o grafkom -lm
./grafkom
```

---

## Input Program

Program akan meminta input:

| Parameter | Keterangan | Contoh |
|---|---|---|
| Lebar canvas | Ukuran canvas (pixel) | `800` |
| Tinggi canvas | Ukuran canvas (pixel) | `800` |
| Koordinat X pusat | Posisi tengah lingkaran | `400` |
| Koordinat Y pusat | Posisi tengah lingkaran | `400` |
| Radius | Jari-jari lingkaran | `200` |
| Jumlah garis | Garis radius/dekorasi | `12` |
| Clip Window | xmin, ymin, xmax, ymax | `250 250 550 550` |
| H (Hue) | 0.0 – 360.0 | `210.0` |
| S (Saturation) | 0.0 – 1.0 | `0.85` |
| V (Value) | 0.0 – 1.0 | `0.95` |

> Tekan Enter pada setiap prompt untuk menggunakan nilai default.

---

## Output

Dua file BMP dihasilkan di folder `output/`:

- **`result_full.bmp`** — Semua garis radius digambar dengan **Bresenham**, tanpa clipping. Border clip window ditampilkan sebagai referensi.
- **`result_clipped.bmp`** — Garis radius digambar dengan **DDA** dan di-clip menggunakan **Cohen-Sutherland**. Hanya bagian garis di dalam window yang terlihat.

---

## Penjelasan Algoritma

### 1. HSV → RGB (color_convert.c)
Konversi manual menggunakan rumus:
- `C = V × S` (chroma)
- `X = C × (1 – |H/60 mod 2 – 1|)`
- Mapping ke sektor 0–5 berdasarkan H/60°

### 2. Midpoint Circle Algorithm (circle_algo.c)
- Mulai dari titik `(0, r)`, gunakan decision parameter `d = 1 - r`
- Plot 8 titik simetri per iterasi
- Kompleksitas: O(r)

### 3. Bresenham Line (line_algo.c)
- Integer-only arithmetic
- Decision variable `err = dx - dy`
- Menangani semua 8 arah garis

### 4. DDA Line (line_algo.c)
- Floating-point increment `(1/steps)` per langkah
- `steps = max(|Δx|, |Δy|)`

### 5. Cohen-Sutherland Clipping (clipping.c)
- Setiap titik diberi **region code** 4-bit (LEFT/RIGHT/BOTTOM/TOP)
- **Trivial Accept**: RC0 OR RC1 = 0
- **Trivial Reject**: RC0 AND RC1 ≠ 0
- **Iteratif**: potong garis dengan tepi window, perbarui RC

---

## Contoh Visual

```
Canvas 800×800:

  +--------------------------------+
  |   . . grid latar . . .        |
  |        .  .  .                |
  |      ___________              |
  |    /             \   ← Lingkaran (Midpoint Circle, warna HSV→RGB)
  |   | +---+---+   |            |
  |   | |   |   |   |  ← Clip   |
  |   | | \ | / |   |    Window  |
  |   | |  \|/  |   |            |
  |   | |--[O]--|   |  ← Garis radius (di-clip oleh Cohen-Sutherland)
  |   | |  /|\  |   |            |
  |   | | / | \ |   |            |
  |   | +---+---+   |            |
  |    \_____________/            |
  +--------------------------------+
```
