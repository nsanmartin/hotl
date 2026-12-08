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

#include <stdio.h>
#include <stdlib.h>
#include <utests.h>

/* Real calloc captured before the macro is installed. */
static void* (*g_real_calloc)(size_t, size_t) = NULL;
static int g_calloc_fail = 0;

static void*
mock_calloc(size_t n, size_t sz) {
    if (g_calloc_fail) { g_calloc_fail = 0; return NULL; }
    return g_real_calloc(n, sz);
}

/* Deterministic hash: int -> int, so key 100 always lands on 100 % len. */
static size_t
mock_hash(int* k) { return (size_t)*k; }

#define Hotl_LipMap_KT    int
#define Hotl_LipMap_VT    int
#define Hotl_LipMap_K_Hash mock_hash
#define calloc            mock_calloc
#include <lipmap.h>
#undef calloc


static int
test_init_alloc_fail(void) {
    int status = 1;
    LipOf(int,int)* x = &(LipOf(int,int)){0};

    /* First init: calloc fails -> init must return non-zero. */
    g_calloc_fail = 1;
    int err = lipfn(int,int,init)(x, (LipInitArgs){.sz = 10});
    utest_assert(err != 0, clean);

    /* The map must be safe to inspect/re-init. */
    utest_assert(lipsz(x) == 0, clean);
    utest_assert(x->zero    == NULL, clean);
    utest_assert(x->inserts == 0, clean);

    /* Second init: calloc works -> success. */
    err = lipfn(int,int,init)(x, (LipInitArgs){.sz = 10});
    utest_assert(!err, clean);
    utest_assert(lipsz(x) == 10, clean);

    status = 0;
clean:
    g_calloc_fail = 0;
    lipfn(int,int,clean)(x);
    return status;
}


static int
test_set_grow_alloc_fail(void) {
    int status = 1;
    LipOf(int,int)* x = &(LipOf(int,int)){0};

    /* Small table + tiny attempt budget: keys 100 and 101 fill it, key 102
       forces __dup. */
    int err = lipfn(int,int,init)(x,
            (LipInitArgs){.sz = 2, .attempts = 2});
    utest_assert(!err, clean);

    int k1 = 100, v1 = -1;
    int k2 = 101, v2 = -2;
    utest_assert(!lipfn(int,int,set)(x, &k1, &v1), clean);
    utest_assert(!lipfn(int,int,set)(x, &k2, &v2), clean);
    utest_assert(x->inserts == 2, clean);
    utest_assert(x->attempts == 2, clean);

    /* Trigger __dup with calloc failing. */
    g_calloc_fail = 1;
    int k3 = 102, v3 = -3;
    err = lipfn(int,int,set)(x, &k3, &v3);
    utest_assert(err != 0, clean);              /* set() must report failure */

    /* --- Invariants the map must keep after a failed grow ------------- */
    utest_assert(lipsz(x)        == 2, clean);
    utest_assert(x->inserts      == 2, clean);
    utest_assert(x->attempts     == 2, clean);

    /* Old entries still readable. */
    int* g = lipfn(int,int,get)(x, &k1);
    utest_assert(g && *g == v1, clean);
    g = lipfn(int,int,get)(x, &k2);
    utest_assert(g && *g == v2, clean);

    /* New entry must not have been inserted. */
    g = lipfn(int,int,get)(x, &k3);
    utest_assert(!g, clean);

    /* Retry with working calloc: insert must now succeed. */
    utest_assert(!lipfn(int,int,set)(x, &k3, &v3), clean);
    g = lipfn(int,int,get)(x, &k3);
    utest_assert(g && *g == v3, clean);

    status = 0;
clean:
    g_calloc_fail = 0;
    lipfn(int,int,clean)(x);
    return status;
}


int
main(void) {
    g_real_calloc = calloc;             /* capture real calloc before mock */
    int failures = test_init_alloc_fail()
                 + test_set_grow_alloc_fail();
    if (failures) {
        fprintf(stderr, "%d test%s failed\n",
                failures, failures == 1 ? "" : "s");
    } else {
        printf("%s: Tests Ok!\n", __FILE__);
    }
    return failures;
}
