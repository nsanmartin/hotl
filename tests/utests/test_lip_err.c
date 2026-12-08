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
       //
#include <stdio.h>
#include <string.h>
#include <utests.h>

/* Overridable LipKTCpy that can be told to fail */
static int  cpy_fail_at = -1;
static long cpy_calls   = 0;

static int my_cpy(int* dst, const int* src) {
    long idx = cpy_calls++;
    if (cpy_fail_at >= 0 && idx >= cpy_fail_at) return -1;
    *dst = *src;
    return 0;
}

/* Overridable LipKTClean that counts invocations */
static long clean_calls = 0;
static void my_clean(int* p) { (void)p; ++clean_calls; }

#define Hotl_LipSet_T        int
#define Hotl_LipSet_T_Cpy    my_cpy
#define Hotl_LipSet_T_Clean  my_clean
#include <lipset.h>

#define Reset__calls() do { cpy_calls = 0; cpy_fail_at = -1; clean_calls = 0; } while (0)

/* insert returns -1 when LipKTCpy fails and does not bump inserts. */
static int test_0(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    Reset__calls();
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=4});
    utest_assert(!err, clean);

    cpy_fail_at = 0;
    int k = 5;
    err = lipfn(int,insert)(x, &k);
    utest_assert(err < 0, clean);                     /* error propagated */
    utest_assert(x->inserts == 0, clean);

    /* After clearing the fail flag, insertion must succeed again */
    cpy_fail_at = -1;
    err = lipfn(int,insert)(x, &k);
    utest_assert(err == 0, clean);
    utest_assert(x->inserts == 1, clean);

    Reset__calls();
    status = 0;
clean:
    lipfn(int,clean)(x);
    Reset__calls();
    return status;
}

/* del on absent keys (both zero and non-zero) returns -1. */
static int test_1(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    Reset__calls();
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=4});
    utest_assert(!err, clean);

    int k = 42;
    err = lipfn(int,del)(x, &k);
    utest_assert(err < 0, clean);                 /* non-zero absent */
    k = 0;
    err = lipfn(int,del)(x, &k);
    utest_assert(err < 0, clean);                 /* zero absent */

    err = lipfn(int,insert)(x, &k);
    utest_assert(err == 0, clean);
    err = lipfn(int,del)(x, &k);
    utest_assert(err == 0, clean);
    err = lipfn(int,del)(x, &k);
    utest_assert(err < 0, clean);                 /* second delete fails */

    Reset__calls();
    status = 0;
clean:
    lipfn(int,clean)(x);
    Reset__calls();
    return status;
}

/* LipKTClean is invoked exactly once per deleted entry. */
static int test_2(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    Reset__calls();
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=4});
    utest_assert(err == 0, clean);

    int k = 7;
    err = lipfn(int,insert)(x, &k);
    utest_assert(err == 0, clean);
    long before = clean_calls;

    err = lipfn(int,del)(x, &k);
    utest_assert(err == 0, clean);
    utest_assert(clean_calls == before + 1, clean);

    Reset__calls();
    status = 0;
clean:
    lipfn(int,clean)(x);
    Reset__calls();
    return status;
}

/* LipKTClean is invoked for every slot by clean() (inserts). */
static int test_3(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    Reset__calls();
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=8});
    utest_assert(!err, clean);

    for (int i = 1; i <= 4; ++i) {
        err = lipfn(int,insert)(x, &i);
        utest_assert(err == 0, clean);
    }
    long before = clean_calls;

    lipfn(int,clean)(x);
    utest_assert(clean_calls == before + 4, clean);
    utest_assert(x->inserts == 0,           clean);
    utest_assert(x->zero    == NULL,        clean);

    Reset__calls();
    status = 0;
clean:
    lipfn(int,clean)(x);
    Reset__calls();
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
