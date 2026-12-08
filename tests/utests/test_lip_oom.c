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

/* ---- mock calloc ---------------------------------------------------- */
static void* (*real_calloc)(size_t, size_t) = calloc;

static long calloc_fail_at = -1;    /* -1: never; N: fail on Nth call  */
static long calloc_calls   = 0;

static void* mock_calloc(size_t n, size_t sz) {
    long idx = calloc_calls++;
    if (calloc_fail_at >= 0 && idx >= calloc_fail_at) return NULL;
    return real_calloc(n, sz);
}
#define calloc mock_calloc
/* --------------------------------------------------------------------- */

#define Hotl_LipSet_T int
#include <lipset.h>

#define RESET_MOCK() do { calloc_calls = 0; calloc_fail_at = -1; } while (0)

/* init returns -1 when calloc fails; nothing else crashes. */
static int test_0(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};

    RESET_MOCK();
    calloc_fail_at = 0;
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=4});
    utest_assert(err < 0, clean);            /* expect failure */
    RESET_MOCK();

    /* Retry on a fresh struct (do not reuse a possibly half-init'd one). */
    LipOf(int)* y = &(LipOf(int)){0};
    err = lipfn(int,init)(y, (LipInitArgs){.sz=4});
    utest_assert(!err, clean);
    utest_assert(y->table.len == 4, clean);
    lipfn(int,clean)(y);

    status = 0;
clean:
    RESET_MOCK();
    return status;
}

/* __dup fails during grow: init ok, first insert ok, then calloc fails
 * on the second insert (which must trigger __dup).  The first key must
 * still be intact and the failed key must not be in the table. */
static int test_1(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};

    RESET_MOCK();
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=1});   /* attempts=1 */
    utest_assert(!err, clean);

    int k1 = 1;
    err = lipfn(int,insert)(x, &k1);
    utest_assert(!err, clean);

    /* Fail the calloc that __dup will perform. */
    calloc_fail_at = calloc_calls;
    int k2 = 2;
    err = lipfn(int,insert)(x, &k2);
    utest_assert(err, clean);                             /* expect failure */
    RESET_MOCK();

    /* Old key still present, new key absent, inserts unchanged. */
    int* g = lipfn(int,find)(x, &k1);
    utest_assert(g,     clean);
    utest_assert(*g == k1, clean);
    g = lipfn(int,find)(x, &k2);
    utest_assert(!g, clean);
    utest_assert(x->inserts == 1, clean);

    status = 0;
clean:
    lipfn(int,clean)(x);
    RESET_MOCK();
    return status;
}

int main(void) {
    int failures = test_0() + test_1();
    if (failures)
        fprintf(stderr, "%d test%s failed\n", failures, failures == 1 ? "" : "s");
    else
        printf("%s: Tests Ok!\n", __FILE__);
    return failures;
}
