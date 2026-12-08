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
#include <string.h>
#include <utests.h>

#define Hotl_LipSet_T int
#include <lipset.h>                      /* LipOf(int) */

/* insert zero once, find it, delete it, make sure l->zero flips */
static int test_0(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=4});
    utest_assert(!err, clean);

    int k = 0;
    err = lipfn(int,insert)(x, &k);
    utest_assert(!err, clean);
    utest_assert(x->zero != NULL,  clean);
    utest_assert(x->inserts == 1,  clean);

    int* g = lipfn(int,find)(x, &k);
    utest_assert(g,   clean);
    utest_assert(*g == 0, clean);

    err = lipfn(int,del)(x, &k);
    utest_assert(!err, clean);
    utest_assert(x->zero == NULL, clean);
    utest_assert(x->inserts == 0, clean);

    status = 0;
clean:
    lipfn(int,clean)(x);
    return status;
}

/* second insert of zero must return "already existed" (== 1) */
static int test_1(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=4});
    utest_assert(!err, clean);

    int k = 0;
    err = lipfn(int,insert)(x, &k);
    utest_assert(err == 0, clean);     /* new */
    err = lipfn(int,insert)(x, &k);
    utest_assert(err == 1, clean);     /* already existed */
    utest_assert(x->inserts == 1, clean);

    status = 0;
clean:
    lipfn(int,clean)(x);
    return status;
}

/* zero / non-zero delete on an *empty* table */
static int test_2(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=4});
    utest_assert(!err, clean);

    int k = 0;
    err = lipfn(int,del)(x, &k);
    utest_assert(err, clean);          /* zero not present */

    k = 7;
    err = lipfn(int,del)(x, &k);
    utest_assert(err, clean);          /* non-zero not present */

    status = 0;
clean:
    lipfn(int,clean)(x);
    return status;
}

/* regression for the __find ordering bug: mix non-zero keys, zero key,
 * deletes and a zero re-insert; then verify every remaining key is found
 * and the zero entry is still tracked. */
static int test_3(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=8});
    utest_assert(!err, clean);

    int ks[] = { 11, 22, 33, 44, 55 };
    for (size_t i = 0; i < sizeof ks / sizeof *ks; ++i) {
        err = lipfn(int,insert)(x, &ks[i]);
        utest_assert(!err, clean);
    }
    int k0 = 0;
    err = lipfn(int,insert)(x, &k0);
    utest_assert(!err, clean);
    utest_assert(x->inserts == 6,  clean);
    utest_assert(x->zero != NULL,  clean);

    err = lipfn(int,del)(x, &ks[0]);
    utest_assert(!err, clean);
    err = lipfn(int,del)(x, &ks[2]);
    utest_assert(!err, clean);
    utest_assert(x->inserts == 4,  clean);
    utest_assert(x->zero != NULL,  clean);

    err = lipfn(int,del)(x, &k0);
    utest_assert(!err, clean);
    utest_assert(x->zero == NULL,  clean);
    utest_assert(x->inserts == 3,  clean);

    err = lipfn(int,insert)(x, &k0);
    utest_assert(!err, clean);
    utest_assert(x->zero != NULL,  clean);
    utest_assert(x->inserts == 4,  clean);

    for (int i = 0; i < 5; ++i) {
        if (i == 0 || i == 2) continue;
        int* g = lipfn(int,find)(x, &ks[i]);
        utest_assert(g,          clean);
        utest_assert(*g == ks[i],clean);
    }
    int* g = lipfn(int,find)(x, &k0);
    utest_assert(g,      clean);
    utest_assert(*g == 0,clean);

    status = 0;
clean:
    lipfn(int,clean)(x);
    return status;
}

int main(void) {
    int failures = test_0() + test_1() + test_2() + test_3();
    if (failures)
        fprintf(stderr, "%d test%s failed\n", failures, failures == 1 ? "" : "s");
    else
        printf("%s: Tests Ok!\n", __FILE__);
    return failures;
}
