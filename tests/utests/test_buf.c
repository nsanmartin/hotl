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

#define Hotl_Buf_T int
#include <buf.h>

#define Hotl_Buf_T char
#include <buf.h>

/* calloc */
static int
test_0(void) {
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};
    size_t initsz = 4;
    buffn(int, calloc)(x, initsz);
    int* it = buffn(int, begin)(x);
    int* end = buffn(int, end)(x);

    for (; it != end; ++it) {
        utest_assert(it, clean);
        utest_assert(*it == 0, clean);
    }

    utest_assert(buflen(x) == initsz, clean);
    clean_and_ret(status, clean, buffn(int, clean)(x));
}

/* append */
static int
test_1(void) {
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};

    int arr[] = { 3,5,2,5,6,8, -1, -23232};
    size_t arr_size = sizeof arr / sizeof (*arr);
    int* p = arr;

    buffn(int, append)(x, p, arr_size);
    int* it = buffn(int, begin)(x);
    int* end = buffn(int, end)(x);

    for (; it != end; ++it, ++p) {
        utest_assert(it, clean);
        utest_assert(*it == *p, clean);
    }

    utest_assert((size_t)(p-arr) == arr_size, clean);
    utest_assert(8 == arr_size, clean);


    buffn(int, append)(x, arr, arr_size);
    it = buffn(int, begin)(x);
    end = buffn(int, end)(x);
    for (size_t i = 0; i < 8; ++it, ++i) {
        utest_assert(it, clean);
        utest_assert(*it == arr[i], clean);
    }
    for (size_t i = 0; i < 8; ++it, ++i) {
        utest_assert(it, clean);
        utest_assert(*it == arr[i], clean);
    }
    utest_assert((size_t)(it-x->items)/2 == arr_size, clean);
    utest_assert(16 == x->len, clean);

    clean_and_ret(status, clean, buffn(int, clean)(x));
}

/* reset */
static int
test_2(void) {
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};

    int arr[] = { 3,5,2,5,6,8, -1, -23232};
    size_t arr_size = sizeof arr / sizeof (*arr);
    int* p = arr;

    buffn(int, append)(x, p, arr_size);
    buffn(int, reset)(x);
    utest_assert(x->len == 0, clean);


    buffn(int, append)(x, arr, arr_size);
    int* it = buffn(int, begin)(x);
    for (size_t i = 0; i < 8; ++it, ++i) {
        utest_assert(it, clean);
        utest_assert(*it == arr[i], clean);
    }
    utest_assert((size_t)(it-x->items) == arr_size, clean);
    utest_assert(8 == x->len, clean);
    int* end = buffn(int, end)(x);
    utest_assert(it == end, clean);

    clean_and_ret(status, clean, buffn(int, clean)(x));
}

static int test_3_check(BufOf(int)*x, int* a, size_t n) {
    buffn(int, append)(x, a, n);

    int* it = buffn(int, begin)(x);
    for(size_t i = 0
        ; it != buffn(int, end)(x)
        ; ++it, ++i
    ) {
        utest_assert_ret(it); utest_assert_ret(*it == a[i]);
    }
    utest_assert_ret(n == (size_t)(it-buffn(int, begin)(x)));
    utest_assert_ret(n == x->len);

    buffn(int, reset)(x);
    return 0;
}

static int
test_3(void) {
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};

    int a1[1] = { 3 };
    int a2[2] = { 3, 4 };
    int a3[3] = { 3, 4, 5 };
    int a4[4] = { 4, 5, 6, 7 };
    int a5[5] = { 4, 5, 6, 7 };
    int a6[6] = { 4, 5, 6, 7, 8 };
    int a7[7] = { 4, 5, 6, 7, 8, 9 };
    int a8[8] = { 4, 5, 6, 7, 8, 9, 10 };
    int a9[9] = { 4, 5, 6, 7, 8, 9, 10, 11 };

    utest_assert(!test_3_check(x, a1, sizeof a1 / sizeof(int)), clean);
    utest_assert(!test_3_check(x, a2, sizeof a2 / sizeof(int)), clean);
    utest_assert(!test_3_check(x, a3, sizeof a3 / sizeof(int)), clean);
    utest_assert(!test_3_check(x, a4, sizeof a4 / sizeof(int)), clean);
    utest_assert(!test_3_check(x, a5, sizeof a5 / sizeof(int)), clean);
    utest_assert(!test_3_check(x, a6, sizeof a6 / sizeof(int)), clean);
    utest_assert(!test_3_check(x, a7, sizeof a7 / sizeof(int)), clean);
    utest_assert(!test_3_check(x, a8, sizeof a8 / sizeof(int)), clean);
    utest_assert(!test_3_check(x, a9, sizeof a9 / sizeof(int)), clean);

    clean_and_ret(status, clean, buffn(int, clean)(x));
}


static int
test_4(void) {
    int* elem;
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};

    //            0   1   2   3   4  5  6  7  8  9  10
    int arr[] = {-5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5};

    buffn(int, append)(x, arr+5, 1);
    elem = buffn(int, at)(x, 0);
    utest_assert(elem, clean);
    utest_assert(*elem == 0, clean);

    elem = buffn(int, at)(x, 4);
    utest_assert(!elem, clean);

    buffn(int, append)(x, arr+6, 4);
    elem = buffn(int, at)(x, 0);
    utest_assert(elem, clean);
    utest_assert(*elem == 0, clean);

    elem = buffn(int, at)(x, 4);
    utest_assert(elem, clean);
    utest_assert(*elem == 4, clean);

    clean_and_ret(status, clean, buffn(int, clean)(x));
}


/* custom comparator instantiation (compare by absolute value) */
typedef struct { int v; } AbsInt;
#define Hotl_Buf_T AbsInt
#define Hotl_Buf_T_Cmp(a, b) (abs((a)->v) - abs((b)->v))
#include <buf.h>

/* custom cleaner instantiation */
typedef struct { int v; int cleaned; } CleanInt;
#define Hotl_Buf_T CleanInt
#define Hotl_Buf_T_Clean(p) ((p)->cleaned = 1)
#include <buf.h>


/* calloc on a non-empty buffer: must append zero-initialised storage,
 * preserve existing elements and return a pointer to the new region. */
static int
test_5(void) {
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};

    int arr[] = { 1, 2, 3 };
    buffn(int, append)(x, arr, 3);

    int* p = buffn(int, calloc)(x, 4);
    utest_assert(p, clean);
    utest_assert(x->len == 7, clean);
    utest_assert(x->capacity >= 7, clean);
    utest_assert(x->items[0] == 1, clean);
    utest_assert(x->items[1] == 2, clean);
    utest_assert(x->items[2] == 3, clean);
    for (size_t i = 3; i < 7; ++i) {
        utest_assert(x->items[i] == 0, clean);
    }
    utest_assert(p == x->items + 3, clean);

    clean_and_ret(status, clean, buffn(int, clean)(x));
}

/* find: present, absent, empty buffer, NULL arguments. */
static int
test_6(void) {
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};

    int arr[] = { 10, 20, 30, 40, 50 };
    buffn(int, append)(x, arr, 5);

    int needle = 30;
    int* found = buffn(int, find)(x, &needle);
    utest_assert(found, clean);
    utest_assert(*found == 30, clean);
    utest_assert(found == x->items + 2, clean);

    int missing = 99;
    utest_assert(buffn(int, find)(x, &missing) == NULL, clean);

    BufOf(int) empty = {0};
    utest_assert(buffn(int, find)(&empty, &needle) == NULL, clean);

    utest_assert(buffn(int, find)(NULL, &needle) == NULL, clean);
    utest_assert(buffn(int, find)(x, NULL) == NULL, clean);

    clean_and_ret(status, clean, buffn(int, clean)(x));
}

/* at: NULL buffer and out-of-range indices (including SIZE_MAX). */
static int
test_7(void) {
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};

    utest_assert(buffn(int, at)(NULL, 0) == NULL, clean);

    int arr[] = { 1, 2, 3 };
    buffn(int, append)(x, arr, 3);

    utest_assert(buffn(int, at)(x, 3) == NULL, clean);
    utest_assert(buffn(int, at)(x, SIZE_MAX) == NULL, clean);

    int* p = buffn(int, at)(x, 2);
    utest_assert(p, clean);
    utest_assert(*p == 3, clean);

    clean_and_ret(status, clean, buffn(int, clean)(x));
}

/* begin/end: on empty (unallocated) and on allocated-but-reset buffer,
 * the latter must return matching pointers (begin == end == items). */
static int
test_8(void) {
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};

    utest_assert(buffn(int, begin)(x) == NULL, clean);
    utest_assert(buffn(int, end)(x) == NULL, clean);

    int arr[] = { 1, 2, 3 };
    buffn(int, append)(x, arr, 3);
    buffn(int, reset)(x);

    utest_assert(x->items != NULL, clean);
    utest_assert(x->len == 0, clean);
    utest_assert(buffn(int, begin)(x) == x->items, clean);
    utest_assert(buffn(int, end)(x) == x->items, clean);
    utest_assert(buffn(int, begin)(x) == buffn(int, end)(x), clean);

    clean_and_ret(status, clean, buffn(int, clean)(x));
}

/* NULL and zero-length argument handling for append/calloc. */
static int
test_9(void) {
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};
    int arr[] = { 1, 2, 3 };

    utest_assert(buffn(int, append)(NULL, arr, 3) == NULL, clean);
    utest_assert(buffn(int, append)(x, NULL, 3) == NULL, clean);
    utest_assert(buffn(int, append)(x, arr, 0) == NULL, clean);
    utest_assert(buffn(int, calloc)(NULL, 3) == NULL, clean);
    utest_assert(buffn(int, calloc)(x, 0) == NULL, clean);
    utest_assert(x->len == 0, clean);

    clean_and_ret(status, clean, buffn(int, clean)(x));
}

/* Non-int element type: append/find/reset/clean on char buffer. */
static int
test_10(void) {
    int status = 1;
    BufOf(char)* x = &(BufOf(char)){0};

    char s[] = "hello";
    buffn(char, append)(x, s, 5);
    utest_assert(x->len == 5, clean);
    for (size_t i = 0; i < 5; ++i) {
        utest_assert(x->items[i] == s[i], clean);
    }

    char c = 'l';
    char* found = buffn(char, find)(x, &c);
    utest_assert(found, clean);
    utest_assert(*found == 'l', clean);
    utest_assert(found == x->items + 2, clean);

    buffn(char, reset)(x);
    utest_assert(x->len == 0, clean);

    clean_and_ret(status, clean, buffn(char, clean)(x));
}

/* append must return a pointer to the start of the appended region. */
static int
test_11(void) {
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};

    int a[] = { 1, 2 };
    int* p = buffn(int, append)(x, a, 2);
    utest_assert(p, clean);
    utest_assert(p == x->items, clean);

    int b[] = { 3, 4, 5 };
    int* q = buffn(int, append)(x, b, 3);
    utest_assert(q, clean);
    utest_assert(q == x->items + 2, clean);
    utest_assert(*q == 3, clean);

    clean_and_ret(status, clean, buffn(int, clean)(x));
}

/* Custom comparator: find must use Hotl_Buf_T_Cmp, not memcmp. */
static int
test_12(void) {
    int status = 1;
    BufOf(AbsInt)* x = &(BufOf(AbsInt)){0};

    AbsInt arr[] = { { -5 }, { 3 }, { -1 }, { 4 }, { 2 } };
    buffn(AbsInt, append)(x, arr, 5);

    AbsInt needle = { 1 };
    AbsInt* found = buffn(AbsInt, find)(x, &needle);
    utest_assert(found, clean);
    utest_assert(found->v == -1, clean);
    utest_assert(found == x->items + 2, clean);

    AbsInt needle2 = { -2 };
    AbsInt* found2 = buffn(AbsInt, find)(x, &needle2);
    utest_assert(found2, clean);
    utest_assert(found2->v == 2, clean);

    AbsInt missing = { 42 };
    utest_assert(buffn(AbsInt, find)(x, &missing) == NULL, clean);

    clean_and_ret(status, clean, buffn(AbsInt, clean)(x));
}

/* Custom cleaner: reset must invoke Hotl_Buf_T_Clean on every element
 * before zeroing len. clean() must not double-invoke it. */
static int
test_13(void) {
    int status = 1;
    BufOf(CleanInt)* x = &(BufOf(CleanInt)){0};

    CleanInt arr[] = { { 1, 0 }, { 2, 0 }, { 3, 0 } };
    buffn(CleanInt, append)(x, arr, 3);

    utest_assert(x->items, clean);
    utest_assert(x->items[0].cleaned == 0, clean);
    utest_assert(x->items[1].cleaned == 0, clean);
    utest_assert(x->items[2].cleaned == 0, clean);

    buffn(CleanInt, reset)(x);
    utest_assert(x->len == 0, clean);
    utest_assert(x->items[0].cleaned == 1, clean);
    utest_assert(x->items[1].cleaned == 1, clean);
    utest_assert(x->items[2].cleaned == 1, clean);

    clean_and_ret(status, clean, buffn(CleanInt, clean)(x));
}

/* Overflow guards: mul_overflow in calloc, add_overflow in append.
 * Both must return NULL without mutating the buffer. */
static int
test_14(void) {
    int status = 1;
    BufOf(int)* x = &(BufOf(int)){0};

    /* mul_overflow: len * sizeof(int) does not fit in size_t */
    utest_assert(buffn(int, calloc)(x, SIZE_MAX) == NULL, clean);
    utest_assert(buffn(int, calloc)(x, SIZE_MAX / sizeof(int) + 1) == NULL, clean);
    utest_assert(x->len == 0, clean);
    utest_assert(x->items == NULL, clean);

    int arr[] = { 1, 2, 3 };
    buffn(int, append)(x, arr, 3);

    /* add_overflow: x->len + huge does not fit in size_t */
    utest_assert(buffn(int, append)(x, arr, SIZE_MAX) == NULL, clean);
    utest_assert(x->len == 3, clean);
    utest_assert(x->items[0] == 1, clean);
    utest_assert(x->items[1] == 2, clean);
    utest_assert(x->items[2] == 3, clean);

    clean_and_ret(status, clean, buffn(int, clean)(x));
}


int main(void) {
    int failures
        = test_0()
        + test_1()
        + test_2()
        + test_3()
        + test_4()
        + test_5()
        + test_6()
        + test_7()
        + test_8()
        + test_9()
        + test_10()
        + test_11()
        + test_12()
        + test_13()
        + test_14()
        ;

	if (failures) {
		fprintf(stderr, "%d test%s failed\n", failures, (failures == 1 ? "" : "s"));
	} else {
		printf("%s: Tests Ok!\n", __FILE__);
	}
	return failures;
}
