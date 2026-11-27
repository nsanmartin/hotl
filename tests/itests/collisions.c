/* Copyright (C) 2026 Nicolas San Martin

Copying and distribution of this file, with or without modification,
are permitted in any medium without royalty provided the copyright
notice and this notice are preserved.  This file is offered as-is,
without any warranty.*/

#include <limits.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include <hotl.h>
#include <stats.h>
#include <util.h>

typedef struct { size_t* s; size_t n; } Slots;

static void process_line(char* line, Slots* slots) {
    line = skip_space(line);
    while (*line) {
        char* wend = next_space(line);
        if (wend > line) {
            size_t h = hotl_djb2_k33(line, (size_t)(wend-line)) % slots->n;
            ++slots->s[h];
        }
        line = skip_space(wend);
    }
}


static int fill_table(Slots* slots) {
    char* line = 0x0;
    size_t n = 0;
    ssize_t nread = 0;
    while ((nread = getline(&line, &n, stdin)) != -1) {
        if (!line) { perror("Error aborting"); free(line); return -1; }
        process_line(line, slots);
    }
    free(line);
    return 0;
}

static int size_t_cmp(const void* x, const void* y) {
    size_t* xp = (size_t*)x;
    size_t* yp = (size_t*)y;
    if (*xp == *yp) return 0;
    if (*xp < *yp) return -1;
    return 1;
}

static int run(const unsigned long nslots) {
    Slots slots = {.s=malloc(sizeof(size_t)*nslots),.n=nslots};
    if (!slots.s) { return -1; }
    memset(slots.s, 0, slots.n * sizeof(slots.s));

    int err = fill_table(&slots);
    if (err) { return err; }
    qsort(slots.s, slots.n, sizeof(*slots.s), size_t_cmp);

    Stats st;
    stats_init(&st, slots.s, slots.n);
    print_freqs(&st);

    free(slots.s);
    return 0;
}

#define COLLISIONS_HELP\
    "usage: STREAM | %s NSLOTS\n\n"\
    "Reads and hashes words from stdin and print for each collision count the number of slot,\n"\
    "i.e., the number of slots for each quantity of coalitions.\n\n"\
    "Ex:\n"\
    "cat /dev/urandom | tr -cd \"a-z \\n\" | head -c 1000000 | %s 10000\n"
int main(int argc, char* argv[]) {
    if (argc == 2) {
        const unsigned long nslots = strtoul(argv[1], 0, 0);
        run(nslots);
    } else  printf(COLLISIONS_HELP, argv[0], argv[0]);
}
