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

static int g_fail_vt_cpy = 0;
static int
mock_vt_cpy(int* dst, int* src) {
    if (g_fail_vt_cpy) return -1;
    *dst = *src;
    return 0;
}

#define Hotl_LipMap_KT      int
#define Hotl_LipMap_VT      int
#define Hotl_LipMap_VT_Cpy  mock_vt_cpy
#include <lipmap.h>


/* set() of a brand-new key with VT_Cpy failing: the key must be rolled
   back, no insert counted. */
static int
test_set_new_key_vt_cpy_fail(void) {
    int status = 1;
    LipOf(int,int)* x = &(LipOf(int,int)){0};
    utest_assert(!lipfn(int,int,init)(x, (LipInitArgs){.sz = 10}), clean);

    int k = 5, v = 100;
    g_fail_vt_cpy = 1;
    int err = lipfn(int,int,set)(x, &k, &v);
    utest_assert(err != 0, clean);
    utest_assert(x->inserts == 0, clean);

    int* g = lipfn(int,int,get)(x, &k);
    utest_assert(!g, clean);

    /* Retry: should succeed. */
    g_fail_vt_cpy = 0;
    utest_assert(!lipfn(int,int,set)(x, &k, &v), clean);
    g = lipfn(int,int,get)(x, &k);
    utest_assert(g && *g == v, clean);

    status = 0;
clean:
    g_fail_vt_cpy = 0;
    lipfn(int,int,clean)(x);
    return status;
}


/* set() of the zero key with VT_Cpy failing: l->zero must be reset
   (this is the fix in patch.txt). */
static int
test_set_zero_key_vt_cpy_fail(void) {
    int status = 1;
    LipOf(int,int)* x = &(LipOf(int,int)){0};
    utest_assert(!lipfn(int,int,init)(x, (LipInitArgs){.sz = 10}), clean);

    int k = 0, v = 42;
    g_fail_vt_cpy = 1;
    int err = lipfn(int,int,set)(x, &k, &v);
    utest_assert(err != 0, clean);
    utest_assert(x->zero    == NULL, clean);
    utest_assert(x->inserts == 0,    clean);

    utest_assert(!lipfn(int,int,get)(x, &k), clean);

    /* Retry: zero key installs correctly. */
    g_fail_vt_cpy = 0;
    utest_assert(!lipfn(int,int,set)(x, &k, &v), clean);
    utest_assert(x->zero != NULL, clean);
    int* g = lipfn(int,int,get)(x, &k);
    utest_assert(g && *g == v, clean);

    status = 0;
clean:
    g_fail_vt_cpy = 0;
    lipfn(int,int,clean)(x);
    return status;
}


/* get_or_set() of a new non-zero key with VT_Cpy failing: rollback. */
static int
test_get_or_set_new_key_vt_cpy_fail(void) {
    int status = 1;
    LipOf(int,int)* x = &(LipOf(int,int)){0};
    utest_assert(!lipfn(int,int,init)(x, (LipInitArgs){.sz = 10}), clean);

    int k = 5, v = 100;
    g_fail_vt_cpy = 1;
    int* r = lipfn(int,int,get_or_set)(x, &k, &v);
    utest_assert(!r, clean);
    utest_assert(x->inserts == 0, clean);
    utest_assert(!lipfn(int,int,get)(x, &k), clean);

    g_fail_vt_cpy = 0;
    r = lipfn(int,int,get_or_set)(x, &k, &v);
    utest_assert(r && *r == v, clean);

    status = 0;
clean:
    g_fail_vt_cpy = 0;
    lipfn(int,int,clean)(x);
    return status;
}


/* get_or_set() of the zero key with VT_Cpy failing: l->zero must be reset. */
static int
test_get_or_set_zero_key_vt_cpy_fail(void) {
    int status = 1;
    LipOf(int,int)* x = &(LipOf(int,int)){0};
    utest_assert(!lipfn(int,int,init)(x, (LipInitArgs){.sz = 10}), clean);

    int k = 0, v = 42;
    g_fail_vt_cpy = 1;
    int* r = lipfn(int,int,get_or_set)(x, &k, &v);
    utest_assert(!r, clean);
    utest_assert(x->zero    == NULL, clean);   /* fix from patch.txt */
    utest_assert(x->inserts == 0,    clean);
    utest_assert(!lipfn(int,int,get)(x, &k), clean);

    g_fail_vt_cpy = 0;
    r = lipfn(int,int,get_or_set)(x, &k, &v);
    utest_assert(r && *r == v, clean);
    utest_assert(x->zero != NULL, clean);

    status = 0;
clean:
    g_fail_vt_cpy = 0;
    lipfn(int,int,clean)(x);
    return status;
}


/* get_or_set() on an existing key must NOT call LipVTCpy at all. */
static int
test_get_or_set_existing_key(void) {
    int status = 1;
    LipOf(int,int)* x = &(LipOf(int,int)){0};
    utest_assert(!lipfn(int,int,init)(x, (LipInitArgs){.sz = 10}), clean);

    int k = 5, v1 = 100, v2 = 200;
    utest_assert(!lipfn(int,int,set)(x, &k, &v1), clean);

    g_fail_vt_cpy = 1;   /* would explode if VT_Cpy were called */
    int* r = lipfn(int,int,get_or_set)(x, &k, &v2);
    utest_assert(r, clean);
    utest_assert(*r == v1, clean);          /* value is untouched */
    utest_assert(x->inserts == 1, clean);

    status = 0;
clean:
    g_fail_vt_cpy = 0;
    lipfn(int,int,clean)(x);
    return status;
}


/* set() of an existing key with VT_Cpy failing must leave the old value
   intact.*/
static int
test_set_existing_key_vt_cpy_fail(void) {
    int status = 1;
    LipOf(int,int)* x = &(LipOf(int,int)){0};
    utest_assert(!lipfn(int,int,init)(x, (LipInitArgs){.sz = 10}), clean);

    int k = 5, v_old = 100, v_new = 200;
    utest_assert(!lipfn(int,int,set)(x, &k, &v_old), clean);

    g_fail_vt_cpy = 1;
    int err = lipfn(int,int,set)(x, &k, &v_new);
    utest_assert(err != 0, clean);
    utest_assert(x->inserts == 1, clean);

    int* g = lipfn(int,int,get)(x, &k);
    utest_assert(g, clean);
    utest_assert(*g == v_old, clean);

    status = 0;
clean:
    g_fail_vt_cpy = 0;
    lipfn(int,int,clean)(x);
    return status;
}


int
main(void) {
    int failures
        = test_set_new_key_vt_cpy_fail()
        + test_set_zero_key_vt_cpy_fail()
        + test_get_or_set_new_key_vt_cpy_fail()
        + test_get_or_set_zero_key_vt_cpy_fail()
        + test_get_or_set_existing_key()
        + test_set_existing_key_vt_cpy_fail()
        ;
    if (failures) {
        fprintf(stderr, "%d test%s failed\n",
                failures, failures == 1 ? "" : "s");
    } else {
        printf("%s: Tests Ok!\n", __FILE__);
    }
    return failures;
}
