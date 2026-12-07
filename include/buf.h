/* Copyright (C) 2026 Nicolas San Martin

This file is part of hotl.

hotl is free software; you can redistribute it and/or modify it under
the terms of the GNU General Public License as published by the Free
Software Foundation; either version 3, or (at your option) any later
version.

hotl is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
for more details.

You should have received a copy of the GNU General Public License
along with hotl; see the file LICENSE or see
<https://www.gnu.org/licenses/>.  */

/*
 * Buf (Buffer)
 *
 * Buf: T, T_Cmp, T_Cpy, T_Clean -> ArlOf(T)
 * ---
 *  + T       : element type
 *  + T_Cmp   : element ptr comparator. Default: hotl_compare_bytes (memcmp sizeof T)
 *  + T_Cpy   : element ptr copy. Default: hotl_copy_bytes (memmove sizeof T).
 *  + T_Clean : element ptr clean. Default: (void).
 *
 * Methods:
 * -------
 *
 * append  : BufOf(T)*, T*, size_t ->  T*  (invalidates pointers)
 * at      : BufOf(T)*, size_t     ->  T*
 * begin   : BufOf(T)*             ->  T
 * calloc  : BufOf(T)*             ->  T*
 * clean   : BufOf(T)*             ->  void
 * end     : BufOf(T)*             ->  T
 * find    : BufOf(T)*, T*         ->  T*
 * prepend : BufOf(T)*, T*, size_t ->  T*
 * reset   : BufOf(T)*             ->  void
 *
 */

#include <hotl.h>

#ifndef Hotl_Buf_T
#error "Template type Hotl_Buf_T undefined"
#endif

#define buflen(B) (B)->len
typedef struct BufOf(Hotl_Buf_T) {
    Hotl_Buf_T* items;
    size_t len;
    size_t capacity;
} BufOf(Hotl_Buf_T);


static inline Hotl_Buf_T*
buffn(Hotl_Buf_T, calloc)(BufOf(Hotl_Buf_T)* a, size_t len) {
    if (!len || !a) { return NULL; }

    if (hotl_size_t_mul_overflow(len, sizeof(Hotl_Buf_T))) { return NULL; }
    const size_t len_x_size = len * sizeof(Hotl_Buf_T); 

    if (!a->items) {
        a->items    = calloc(len, sizeof(Hotl_Buf_T)); 
        if (!a->items) return NULL;
        a->len      = len;
        a->capacity = len;
        return a->items;
    }

    if (hotl_size_t_add_overflow(a->len, len)) { return NULL; }
    const size_t added_len   = a->len + len;
    const size_t rest_offset = a->len;

    if (added_len > a->capacity) {
        if (hotl_size_t_mul_overflow(added_len, sizeof(Hotl_Buf_T))) { return NULL; }
        Hotl_Buf_T* reallocated = realloc((void*)a->items, added_len * sizeof(Hotl_Buf_T));
        if (!reallocated) { /* realloc error */ return NULL; }

        a->capacity  = added_len;
        a->items     = reallocated;
    }

    memset((void*)(a->items + a->len), 0, len_x_size);
    a->len += len;
    return a->items + rest_offset;
}

/* deprecated */
static inline Hotl_Buf_T*
buffn(Hotl_Buf_T, __ensure_extra_capacity)(BufOf(Hotl_Buf_T)* b, size_t len) {
    if (!b || !len) { return NULL; }
    if (hotl_size_t_add_overflow(b->len, len)) { return NULL; }

    const size_t added_len   = b->len + len;
    const size_t rest_offset = b->len;

    if (added_len > b->capacity) {
        if (hotl_size_t_mul_overflow(added_len, sizeof(Hotl_Buf_T))) { return NULL; }
        Hotl_Buf_T* reallocated = realloc((void*)b->items, added_len * sizeof(Hotl_Buf_T));
        if (!reallocated) { /* realloc error */ return NULL; }

        b->capacity = added_len;
        b->items    = reallocated;
    }

    return b->items + rest_offset;
} 


static inline Hotl_Buf_T*
buffn(Hotl_Buf_T, append)(BufOf(Hotl_Buf_T)* b, Hotl_Buf_T* data, size_t len) {
    if (!b || !data || !len) { return NULL; }
    if (hotl_size_t_add_overflow(b->len, len)) { return NULL; }
    const size_t total_len   = b->len + len;
    const size_t rest_offset = b->len;

    if (total_len > b->capacity) {
        if (hotl_size_t_mul_overflow(total_len, sizeof(Hotl_Buf_T))) return NULL;
        const size_t total_len_x_size = total_len * sizeof(Hotl_Buf_T);

        Hotl_Buf_T* new_buf = malloc(total_len_x_size);
        if (!new_buf) { /* malloc error */ return NULL; }

        if (b->len)
            memcpy((void*)new_buf, b->items, b->len * sizeof(Hotl_Buf_T));
        /* len * size will not overflow since len <= total_len */
        memcpy((void*)(new_buf + b->len), data, len * sizeof(Hotl_Buf_T));
        free((void*)b->items);
        b->len      += len;
        b->capacity  = total_len;
        b->items     = new_buf;
    } else {

        if (hotl_size_t_mul_overflow(len, sizeof(Hotl_Buf_T))) return NULL;
        const size_t data_len_x_size = len * sizeof(Hotl_Buf_T);
        memmove((void*)(b->items + b->len), data, data_len_x_size);
        b->len += len;
    }
    return b->items + rest_offset;
}


static inline Hotl_Buf_T*
buffn(Hotl_Buf_T, at)(BufOf(Hotl_Buf_T)* a, size_t ix) {
    if (!a || ix >= a->len) return NULL;
    return &a->items[ix];
}

#ifndef Hotl_Buf_T_Cmp
#define Hotl_Buf_T_Cmp(S1, S2) hotl_compare_bytes(S1, S2, sizeof(Hotl_Buf_T))
#endif // Hotl_Buf_T_Cmp


static inline Hotl_Buf_T* buffn(Hotl_Buf_T, begin)(BufOf(Hotl_Buf_T)*a) {
    if (!a) abort();
    return a->items;
}

static inline Hotl_Buf_T*
buffn(Hotl_Buf_T, end)(BufOf(Hotl_Buf_T)*a) {
    if (!a) abort();
    return  a->len ? a->items + a->len : a->items;
}

static inline Hotl_Buf_T*
buffn(Hotl_Buf_T, find) (BufOf(Hotl_Buf_T)* a, Hotl_Buf_T* x) {
    if (!a || !x) return NULL;
    for (size_t i = 0; i < a->len; ++i) {
        Hotl_Buf_T* addr = &a->items[i];
        if (Hotl_Buf_T_Cmp(addr, x) == 0) { return addr; }
    }
    return NULL;
}


static inline void
buffn(Hotl_Buf_T, reset)(BufOf(Hotl_Buf_T)*a) {
    if (!a) abort();
#ifdef Hotl_Buf_T_Clean
    for (Hotl_Buf_T* it = buffn(Hotl_Buf_T, begin)(a); it != buffn(Hotl_Buf_T,end)(a); ++it) {
        Hotl_Buf_T_Clean(it);
    }
#endif
    a->len = 0;
}


static inline void
buffn(Hotl_Buf_T, clean)(BufOf(Hotl_Buf_T)*a) {
    buffn(Hotl_Buf_T, reset)(a);
    free((void*)a->items);
    *a = (BufOf(Hotl_Buf_T)){0};
}

#undef Hotl_Buf_T
#undef Hotl_Buf_T_Cmp
#undef Hotl_Buf_T_Clean

