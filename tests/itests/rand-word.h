/* Copyright (C) 2026 Nicolas San Martin

Copying and distribution of this file, with or without modification,
are permitted in any medium without royalty provided the copyright
notice and this notice are preserved.  This file is offered as-is,
without any warranty.*/

#ifndef __RAND_WORD_HOTL_H__
#define __RAND_WORD_HOTL_H__

#include <stdlib.h>


static inline void fill_int_word_rand(char* int_word, size_t len) {
    int rand_int = 0;
    char* rand_int_str = (char*)&rand_int;
    for (size_t i = 0; i < len; ++i) {
        const size_t int_ix = i % sizeof(int);
        if (int_ix == 0) rand_int = rand();

        unsigned char c = (unsigned char)rand_int_str[int_ix];
        int_word[i] = (char)('A' + (c % ('Z' - 'A')));
    }
}


static inline size_t fill_2_int_or_less_word_rand(char* w, size_t max_wlen) {
    size_t wlen = 1 + (size_t)rand() % max_wlen;
    fill_int_word_rand(w, max_wlen);
    w[wlen] = '\0';
    return wlen;
}

#endif
