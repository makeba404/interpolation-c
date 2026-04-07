CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
LDFLAGS = -lm

SRCDIR = src
INCDIR = include
OBJDIR = obj
BINDIR = bin

SOURCES = $(SRCDIR)/lagrange_newton.c $(SRCDIR)/chebyshev.c $(SRCDIR)/hermite.c $(SRCDIR)/multidim.c
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))
MAIN_SRC = $(SRCDIR)/main.c
TARGET = $(BINDIR)/interpolate

all: $(TARGET)

$(TARGET): $(OBJECTS) $(MAIN_SRC)
	@mkdir -p $(BINDIR)
	$(CC) $(CFLAGS) $(OBJECTS) $(MAIN_SRC) -o $@ $(LDFLAGS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(BINDIR)

.PHONY: all clean