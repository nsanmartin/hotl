# Copyright (C) 2026 Nicolas San Martin

# Copying and distribution of this file, with or without modification,
# are permitted in any medium without royalty provided the copyright
# notice and this notice are preserved.  This file is offered as-is,
# without any warranty.

CFLAGS ?= -g  \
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
INCLUDE=-I../../include -I../
HEADERS=$(wildcard $(INCLUDE)/*.h)
SRCS=$(wildcard $(SRCDIR)/*.c)
OBJ=$(SRCS:src/%.c=$(OBJDIR)/%.o)

test_all: test_lipmap test_arl test_buf test_lipset \
	test_lip_zero test_lip_err test_lip_iter test_lip_oom test_lip_dup \
	test_lipmap_alloc_fail test_lipmap_kt_cpy_fail test_lipmap_vt_cpy_fail
	$(BUILD)/test_lipmap \
		&& $(BUILD)/test_arl \
		&& $(BUILD)/test_buf \
		&& $(BUILD)/test_lipset \
		&& $(BUILD)/test_lip_zero \
		&& $(BUILD)/test_lip_err \
		&& $(BUILD)/test_lip_iter \
		&& $(BUILD)/test_lip_oom \
		&& $(BUILD)/test_lip_dup  \
		&& $(BUILD)/test_lipmap_alloc_fail \
		&& $(BUILD)/test_lipmap_kt_cpy_fail \
		&& $(BUILD)/test_lipmap_vt_cpy_fail



test_%: test_%.c
	$(CC) -E $(CFLAGS) $(INCLUDE) -I. -o $(BUILD)/$@-E.c $<
	$(CC) $(CFLAGS) $(SANITIZE_FLAGS) $(INCLUDE) -I. -o $(BUILD)/$@ $^


$(OBJDIR)/%.o: $(SRCDIR)/%.c $(HEADERS)
	$(CC) $(CFLAGS) $(SANITIZE_FLAGS) \
		$(INCLUDE)    \
		-c -o $@     	\
		$< 

clean:
	find build -type f -delete
	if [ -f tags ]; then rm tags; fi

