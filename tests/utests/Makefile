# Copyright (C) 2026 Nicolas San Martin

# Copying and distribution of this file, with or without modification,
# are permitted in any medium without royalty provided the copyright
# notice and this notice are preserved.  This file is offered as-is,
# without any warranty.

CFLAGS = -g -O2 \
	-D_FORTIFY_SOURCE=3 \
	-Wall \
	-Wcast-align \
	-Wconversion \
	-Werror \
	-Wextra \
	-Wformat=2 \
	-Winit-self \
	-Wl,-z,noexecstack \
	-Wl,-z,now \
	-Wl,-z,relro \
	-Wmissing-prototypes \
	-Wnull-dereference \
	-Wold-style-definition \
	-Wshadow \
	-Wtrampolines \
	-Wuninitialized \
	-Wunused-function \
	-Wunused-label \
	-Wunused-result \
	-Wunused-value \
	-Wunused-variable \
	-fPIE -pie \
	-fstack-clash-protection \
	-fstack-protector-strong \
	-ftrivial-auto-var-init=zero \
	-pedantic  

SANITIZE_FLAGS:= -fsanitize=leak -fsanitize=address -fsanitize=undefined \
				 -fsanitize=null -fsanitize=bounds -fsanitize=pointer-overflow

BUILD=../build
OBJDIR=$(BUILD)
SRCDIR=src
INCLUDE=../../include
HEADERS=$(wildcard $(INCLUDE)/*.h)
SRCS=$(wildcard $(SRCDIR)/*.c)
OBJ=$(SRCS:src/%.c=$(OBJDIR)/%.o)

test_all: test_lipmap test_arl test_buf test_lipset
	$(BUILD)/test_lipmap \
		&& $(BUILD)/test_arl \
		&& $(BUILD)/test_buf \
		&& $(BUILD)/test_lipset


test_buf: test_buf.c
	$(CC) -E $(CFLAGS) -I$(INCLUDE) -I. -o $(BUILD)/$@-E.c $<
	$(CC) $(CFLAGS) $(SANITIZE_FLAGS) -I$(INCLUDE) -I. -o $(BUILD)/$@ $^


test_lipmap: test_lipmap.c
	$(CC) -E $(CFLAGS) -I$(INCLUDE) -I. -o $(BUILD)/$@-E.c $<
	$(CC) $(CFLAGS) $(SANITIZE_FLAGS) -I$(INCLUDE) -I. -o $(BUILD)/$@ $^


test_lipset: test_lipset.c
	$(CC) -E $(CFLAGS) -I$(INCLUDE) -I. -o $(BUILD)/$@-E.c $<
	$(CC) $(CFLAGS) $(SANITIZE_FLAGS) -I$(INCLUDE) -I. -o $(BUILD)/$@ $^


test_arl: test_arl.c
	$(CC) -E $(CFLAGS) -I$(INCLUDE) -I. -o $(BUILD)/$@-E.c $<
	$(CC) $(CFLAGS) $(SANITIZE_FLAGS) -I$(INCLUDE) -I. -o $(BUILD)/$@ $^

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(HEADERS)
	$(CC) $(CFLAGS) $(SANITIZE_FLAGS) \
		-I$(INCLUDE)    \
		-c -o $@     	\
		$< 

clean:
	find build -type f -delete
	if [ -f tags ]; then rm tags; fi

