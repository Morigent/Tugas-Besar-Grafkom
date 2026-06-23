# ============================================================
# Makefile — Program Grafika Komputer
# ============================================================
# Gunakan: make         → compile
#          make run     → compile + jalankan
#          make clean   → hapus file hasil compile
# ============================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -O2
LIBS    = -lm
TARGET  = grafkom

SRCS    = main.c \
          bmp_writer.c \
          circle_algo.c \
          line_algo.c \
          clipping.c \
          color_convert.c

OBJS    = $(SRCS:.c=.o)

# ---- Default target ----
all: output $(TARGET)

# ---- Buat folder output jika belum ada ----
output:
	mkdir -p output

# ---- Compile semua ----
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)
	@echo "Build selesai: ./$(TARGET)"

# ---- Compile tiap file .c → .o ----
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# ---- Run ----
run: all
	./$(TARGET)

# ---- Clean ----
clean:
	del /Q *.o $(TARGET).exe 2>nul || rm -f *.o $(TARGET)
	@echo "Clean selesai."

.PHONY: all run clean output
