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

static int g_fail_kt_cpy = 0;
static int
mock_kt_cpy(int* dst, int* src) {
    if (g_fail_kt_cpy) return -1;   /* leave *dst untouched on failure */
    *dst = *src;
    return 0;
}

#define Hotl_LipMap_KT      int
#define Hotl_LipMap_VT      int
#define Hotl_LipMap_KT_Cpy  mock_kt_cpy
#include <lipmap.h>


/* Non-zero key: failed KT copy must not leave a phantom entry. */
static int
test_set_new_key_kt_cpy_fail(void) {
    int status = 1;
    LipOf(int,int)* x = &(LipOf(int,int)){0};
    utest_assert(!lipfn(int,int,init)(x, (LipInitArgs){.sz = 10}), clean);

    int k = 5, v = 100;
    g_fail_kt_cpy = 1;
    int err = lipfn(int,int,set)(x, &k, &v);
    utest_assert(err != 0, clean);
    utest_assert(x->inserts == 0, clean);
    utest_assert(!lipfn(int,int,get)(x, &k), clean);

    /* Retry: succeeds and slot is reusable. */
    g_fail_kt_cpy = 0;
    utest_assert(!lipfn(int,int,set)(x, &k, &v), clean);
    int* g = lipfn(int,int,get)(x, &k);
    utest_assert(g && *g == v, clean);

    status = 0;
clean:
    g_fail_kt_cpy = 0;
    lipfn(int,int,clean)(x);
    return status;
}


static int
test_set_zero_key_kt_cpy_fail(void) {
    int status = 1;
    LipOf(int,int)* x = &(LipOf(int,int)){0};
    utest_assert(!lipfn(int,int,init)(x, (LipInitArgs){.sz = 10}), clean);

    int k = 0, v = 42;
    g_fail_kt_cpy = 1;
    int err = lipfn(int,int,set)(x, &k, &v);
    utest_assert(err != 0, clean);
    utest_assert(x->inserts == 0, clean);

    utest_assert(x->zero == NULL, clean);
    utest_assert(!lipfn(int,int,get)(x, &k), clean);

    /* Map must still recover. */
    g_fail_kt_cpy = 0;
    utest_assert(!lipfn(int,int,set)(x, &k, &v), clean);
    utest_assert(x->zero != NULL, clean);
    int* g = lipfn(int,int,get)(x, &k);
    utest_assert(g && *g == v, clean);

    status = 0;
clean:
    g_fail_kt_cpy = 0;
    lipfn(int,int,clean)(x);
    return status;
}


int
main(void) {
    int failures
        = test_set_new_key_kt_cpy_fail()
        + test_set_zero_key_kt_cpy_fail()
        ;
    if (failures) {
        fprintf(stderr, "%d test%s failed\n",
                failures, failures == 1 ? "" : "s");
    } else {
        printf("%s: Tests Ok!\n", __FILE__);
    }
    return failures;
}
