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
#include <utests.h>

static size_t hash_const(int* k) { (void)k; return 0; }

#define Hotl_LipSet_T      int
#define Hotl_LipSet_Hash   hash_const
#include <lipset.h>

/* __dup doubles size and preserves all keys. */
static int test_0(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=4});
    utest_assert(!err, clean);

    int ks[] = { 1, 2, 3 };
    for (size_t i = 0; i < sizeof ks / sizeof *ks; ++i) {
        err = lipfn(int,insert)(x, &ks[i]);
        utest_assert(!err, clean);
    }
    size_t before = x->table.len;

    err = lipfn(int,__dup)(x);
    utest_assert(!err, clean);
    utest_assert(x->table.len == before * 2, clean);
    utest_assert(x->inserts   == 3,           clean);

    for (size_t i = 0; i < sizeof ks / sizeof *ks; ++i) {
        int* g = lipfn(int,find)(x, &ks[i]);
        utest_assert(g,           clean);
        utest_assert(*g == ks[i], clean);
    }

    status = 0;
clean:
    lipfn(int,clean)(x);
    return status;
}

/* __dup preserves the distinguished zero entry. */
static int test_1(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=4});
    utest_assert(!err, clean);

    int k0 = 0, k1 = 1;
    err = lipfn(int,insert)(x, &k0);
    utest_assert(!err, clean);
    err = lipfn(int,insert)(x, &k1);
    utest_assert(!err, clean);
    LipEntryOf(int)* zero_before = x->zero;
    utest_assert(zero_before != NULL, clean);

    err = lipfn(int,__dup)(x);
    utest_assert(!err, clean);
    utest_assert(x->zero != NULL, clean);
    utest_assert(x->inserts == 2, clean);

    int* g = lipfn(int,find)(x, &k0);
    utest_assert(g,      clean);
    utest_assert(*g == 0,clean);
    g = lipfn(int,find)(x, &k1);
    utest_assert(g,      clean);
    utest_assert(*g == 1,clean);

    status = 0;
clean:
    lipfn(int,clean)(x);
    return status;
}

/* Retry limit: with constant hash, __insert exhausts attempts on every
 * insert.  After LipMaximumDoublings the table must stop growing.
 * 8 doublings from sz=1 caps table.len at 256. */
static int test_2(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=1});
    utest_assert(!err, clean);

    for (int i = 1; i <= 1000; ++i) {
        if (0 > lipfn(int,insert)(x, &i)) break;        /* errors expected */
    }

    /* Without the bound this would climb to thousands of slots;
     * with it, at most 1 * 2^8. */
    utest_assert(x->inserts <= 256, clean);

    status = 0;
clean:
    lipfn(int,clean)(x);
    return status;
}

int main(void) {
    int failures
        = test_0()
        + test_1()
        + test_2()
        ;
    if (failures)
        fprintf(stderr, "%d test%s failed\n", failures, failures == 1 ? "" : "s");
    else
        printf("%s: Tests Ok!\n", __FILE__);
    return failures;
}
