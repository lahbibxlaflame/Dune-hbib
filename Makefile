# ─────────────────────────────────────────────
#  Makefile – Puzzle Dune
#  Usage :
#    make          → compile
#    make run      → compile + lancer
#    make clean    → supprimer le binaire
# ─────────────────────────────────────────────

CC      = gcc
TARGET  = puzzle
SRCS    = main.c enigme.c
CFLAGS  = -Wall -Wextra -O2 $(shell sdl2-config --cflags)
LIBS    = $(shell sdl2-config --libs) -lSDL2_image -lSDL2_ttf -lSDL2_mixer -lm

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LIBS)
	@echo "✓ Compilation réussie → ./$(TARGET)"

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
