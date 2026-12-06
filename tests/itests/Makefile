# Copyright (C) 2026 Nicolas San Martin
#
# Copying and distribution of this file, with or without modification,
# are permitted in any medium without royalty provided the copyright
# notice and this notice are preserved.  This file is offered as-is,
# without any warranty.

CFLAGS:=-g -O2 \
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

CXXFLAGS:=-g  -Wall -Wextra -Werror -pedantic 

BUILD:=../build
INCLUDE:=-I./ -I../

HOTL_OBJDIR=$(BUILD)
HOTL_SRCDIR=./src
HOTL_INCLUDE=../../include
HOTL_HEADERS=$(wildcard $(HOTL_INCLUDE)/*.h)
HOTL_SRCS=$(wildcard $(HOTL_SRCDIR)/*.c)
HOTL_OBJ=$(HOTL_SRCS:src/%.c=$(HOTL_OBJDIR)/%.o)

all: \
	collisions \
	count-words8 \
	rand-word8s \
	stdin-count-cppmap \
	stdin-count \
	stdin-count-cppmap


collisions: $(HOTL_OBJ)
	$(CC) $(CFLAGS) $(SANITIZE_FLAGS) $(INCLUDE) -I$(HOTL_INCLUDE) \
		-o $(BUILD)/$@ $@.c $^ -lm

count-words8: $(HOTL_OBJ)
	$(CC) $(CFLAGS) $(SANITIZE_FLAGS) $(INCLUDE) -I$(HOTL_INCLUDE) \
		-o $(BUILD)/$@ $@.c $^ -lm

rand-word8s: 
	$(CC) $(CFLAGS) $(SANITIZE_FLAGS) $(INCLUDE) -o $(BUILD)/$@ $@.c 

stdin-count-cppmap: 
	$(CXX) $(CXXFLAGS) -o $(BUILD)/$@ $@.c $^

stdin-count: $(HOTL_OBJ)
	$(CC) $(CFLAGS) $(SANITIZE_FLAGS) $(INCLUDE) -I$(HOTL_INCLUDE) \
		-o $(BUILD)/$@ $@.c $^ -lm

