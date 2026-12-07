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

static int value_cmp(void* x, void* y) {
    return strcmp(x, y);
}

#define Hotl_Arl_T int
#define Hotl_Arl_T_Cmp value_cmp
#include <arl.h>

typedef struct { int x, y; float f; } Foo;
#define Hotl_Arl_T Foo
#include <arl.h>

typedef char* cstr;
static int cstr_copy(cstr* dst, const cstr* src) {
    *dst = strdup(*src);
    return *dst == 0x0;
}

static int cstr_compare(cstr* s, cstr* t) { return strcmp(*s, *t); }
static void cstrp_free(cstr* p) { free(*p); }
#define Hotl_Arl_T cstr
#define Hotl_Arl_T_Cpy cstr_copy
#define Hotl_Arl_T_Cmp cstr_compare
#define Hotl_Arl_T_Clean cstrp_free
#include <arl.h>

typedef Foo* Fooptr;
#define Hotl_Arl_T Fooptr
#include <arl.h>

static int arl_not_found(void) {
    int status = 1;
    ArlOf(int)* x = &(ArlOf(int)){0};

    int v = 1;
    int* ptr = arlfn(int, append)(x, &v);
    utest_assert(ptr, clean);

    int* value = arlfn(int, at)(x, 1);
    utest_assert(!value, clean);

    value = arlfn(int, at)(x, 0);
    utest_assert(value, clean);
    utest_assert(*value == v, clean);

    for (int i = 0; i < 100; ++i) {
        ptr = arlfn(int, append)(x, &i);
        utest_assert(ptr, clean);

        value = arlfn(int, at)(x, (size_t)i + 2);
        utest_assert(!value, clean);
    }

    clean_and_ret(status, clean, arlfn(int, clean)(x));
}

static int test_arl_1(void) {
    int status = 1;
    const size_t test_len = 10000;

    ArlOf(int)* x = &(ArlOf(int)){0};

    for (size_t i = 0; i < test_len; ++i) {
        int v = 3*(int)i;
        int* ptr = arlfn(int, append)(x, &v);
        utest_assert(ptr, clean);
    }

    utest_assert(arl_len(x) == test_len, clean);

    for (size_t i = 0; i < test_len; ++i) {
        int* value = arlfn(int, at)(x, i);
        utest_assert(value, clean);
        utest_assert(*value == 3*(int)i, clean);
    }
    
    clean_and_ret(status, clean, arlfn(int, clean)(x));
}


static int test_arl_2(void) {
    int status = 1;

    ArlOf(Foo)* x = &(ArlOf(Foo)){0};

    utest_assert(x->len == 0, clean);

    Foo* ptr = arlfn(Foo, append)(x, &(Foo){.x=4,.y=7,.f=0});
    utest_assert(ptr, clean);
    Foo* f = arlfn(Foo, at)(x, 0);
    utest_assert(f, clean);
    utest_assert(f->x == 4 && f->y == 7 && f->f == 0, clean);

    clean_and_ret(status, clean, arlfn(Foo, clean)(x));
}

static int test_arl_string(void) {
    int status = 1;

    ArlOf(cstr)* x = &(ArlOf(cstr)){0};
    cstr s = "foo";
    cstr* ptr = arlfn(cstr, append)(x, &s);
    utest_assert(ptr, clean);

    s = "bar";
    ptr = arlfn(cstr, append)(x, &s);
    utest_assert(ptr, clean);

    cstr* v = arlfn(cstr, at)(x, 0);
    utest_assert(v, clean);
    utest_assert(strcmp("foo", *v) == 0, clean);

    v = arlfn(cstr, at)(x, 1);
    utest_assert(v, clean);
    utest_assert(strcmp("bar", *v) == 0, clean);


    clean_and_ret(status, clean, arlfn(cstr, clean)(x));
}


static int test_arl_find_int(void) {
    int status = 1;

    ArlOf(int)* x = &(ArlOf(int)){0};
    //arl_int* x = &arl_empty(int);
    int v = 13;
    int* ptr = arlfn(int, append)(x, &v);
    //arl_append(x, 13);
    utest_assert(ptr, clean);
    v = 9;
    ptr = arlfn(int, append)(x, &v);
    utest_assert(ptr, clean);

    
    v = 13;
    int* intptr = arlfn(int, find)(x, &v);
    utest_assert(intptr, clean);

    v = 9;
    intptr = arlfn(int, find)(x, &v);
    utest_assert(intptr, clean);

    v = 1;
    intptr = arlfn(int, find)(x, &v);
    utest_assert(!intptr, clean);
    
    v = 0;
    intptr = arlfn(int, find)(x, &v);
    utest_assert(!intptr, clean);

    clean_and_ret(status, clean, arlfn(int, clean)(x));
}

static int test_arl_find_string(void) {
    int status = 1;
    ArlOf(cstr)* x = &(ArlOf(cstr)){0};

    cstr s = "foo";
    cstr* ptr = arlfn(cstr, append)(x, &s);
    utest_assert(ptr, clean);

    s = "bar";
    ptr = arlfn(cstr, append)(x, &s);
    utest_assert(ptr, clean);

    s = "foo";
    cstr* strptr = arlfn(cstr, find)(x, &s);
    utest_assert(strptr, clean);

    s = "bar";
    strptr = arlfn(cstr, find)(x, &s);
    utest_assert(strptr, clean);

    s = "1";
    strptr = arlfn(cstr, find)(x, &s);
    utest_assert(!strptr, clean);

    s = "";
    strptr = arlfn(cstr, find)(x, &s);
    utest_assert(!strptr, clean);

    clean_and_ret(status, clean, arlfn(cstr, clean)(x));
}

static int test_arl_it(void) {
    int status = 1;
    const int min = -999;
    const int max = 999;

    ArlOf(int)* x = &(ArlOf(int)){0};
    int* ptr = arlfn(int, append)(x, &min);
    utest_assert(ptr, clean);

    for (int i = min+ 1; i < max + 1; ++i) {
        ptr = arlfn(int, append)(x, &i);
        utest_assert(ptr, clean);
    }

    int* it = arlfn(int, begin)(x); utest_assert(it, clean);
    utest_assert(*it == min, clean);

    for (int i = min; i < max+1; ++i, ++it) {
        utest_assert(it, clean);
        utest_assert(*it == i, clean);
    }


    int i = min;
    int* end = arlfn(int, end)(x);
    for(it = arlfn(int, begin(x)) ; it != end; ++i, ++it) {
        utest_assert(*it == i, clean);
    }

    clean_and_ret(status, clean, arlfn(int, clean)(x));
}



static int test_arl_find_str(void) {
    int status = 1;

    ArlOf(cstr)* x = &(ArlOf(cstr)){0};

    char* foo0 = strdup("foo");
    cstr* ptr = arlfn(cstr, append)(x, &foo0);
    free(foo0);
    utest_assert(ptr, clean);

    char* bar0 = strdup("bar");
    ptr = arlfn(cstr, append)(x, &bar0);
    free(bar0);
    utest_assert(ptr, clean);


    char* foo1 = strdup("foo");
    cstr* strptr = arlfn(cstr, find)(x, &foo1);
    free(foo1);
    utest_assert(strptr, clean);

    cstr lit = "foo";
    ptr = arlfn(cstr, find)(x, &lit);
    utest_assert(ptr, clean);

    lit = "foobar";
    ptr = arlfn(cstr, find)(x, &lit);
    utest_assert(!ptr, clean);

    char* bar1 = strdup("bar");
    ptr = arlfn(cstr, find)(x, &bar1);
    free(bar1);
    utest_assert(ptr, clean);

    char* one = strdup("1");
    ptr = arlfn(cstr, find)(x, &one);
    free(one);
    utest_assert(!ptr, clean);

    char* empty = strdup("");
    ptr = arlfn(cstr, find)(x, &empty);
    free(empty);
    utest_assert(!ptr, clean);


    clean_and_ret(status, clean, arlfn(cstr, clean)(x));
}



/* Type whose T_Cpy can be made to fail, to exercise append's error paths. */
typedef int cpyfail_int;
static int cpyfail_count = 0;
static int cpyfail_copy(cpyfail_int* dst, const cpyfail_int* src) {
    if (cpyfail_count > 0) { --cpyfail_count; return -1; }
    *dst = *src;
    return 0;
}
#define Hotl_Arl_T     cpyfail_int
#define Hotl_Arl_T_Cpy cpyfail_copy
#include <arl.h>

static int test_arl_init_reserve_success(void) {
    int status = 1;
    ArlOf(int) a = {0};

    utest_assert(arlfn(int, init_reserve)(&a, 10) == 0, clean);
    utest_assert(a.capacity == 10, clean);
    utest_assert(a.len      == 0,  clean);
    utest_assert(a.items    != NULL, clean);

    /* append must not trigger a realloc */
    int v = 42;
    int* p = arlfn(int, append)(&a, &v);
    utest_assert(p != NULL,                clean);
    utest_assert(p == arlfn(int, at)(&a, 0), clean);
    utest_assert(a.capacity == 10,          clean);  /* unchanged */
    utest_assert(a.len      == 1,           clean);
    utest_assert(*p == 42,                  clean);

    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}

static int test_arl_init_reserve_invalid(void) {
    int status = 1;
    ArlOf(int) a = {0};

    /* size == 0 */
    utest_assert(arlfn(int, init_reserve)(&a, 0) == -1, clean);
    utest_assert(a.items    == NULL, clean);
    utest_assert(a.capacity == 0,    clean);

    /* NULL arl */
    utest_assert(arlfn(int, init_reserve)(NULL, 10) == -1, clean);

    /* non-empty arl */
    int v = 1;
    utest_assert(arlfn(int, append)(&a, &v), clean);
    utest_assert(arlfn(int, init_reserve)(&a, 5) == -1, clean);
    utest_assert(a.len == 1, clean); /* unchanged */

    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}

static int test_arl_init_reserve_overflow(void) {
    int status = 1;
    ArlOf(int) a = {0};

    /* SIZE_MAX * sizeof(int) overflows -> calloc returns NULL */
    utest_assert(arlfn(int, init_reserve)(&a, SIZE_MAX) == -1, clean);
    utest_assert(a.items    == NULL, clean);
    utest_assert(a.capacity == 0,    clean);
    utest_assert(a.len      == 0,    clean);

    /* arl must still be usable afterwards */
    int v = 7;
    utest_assert(arlfn(int, append)(&a, &v) != NULL, clean);
    int* intptr = arlfn(int, at)(&a, 0);
    utest_assert(intptr,       clean);
    utest_assert(*intptr == 7, clean);

    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}

static int test_arl_init_reserve_zeroed(void) {
    int status = 1;
    ArlOf(Foo) a = {0};

    utest_assert(arlfn(Foo, init_reserve)(&a, 4) == 0, clean);
    utest_assert(a.capacity == 4, clean);
    utest_assert(a.len      == 0, clean);

    /* calloc -> every slot zeroed */
    for (size_t i = 0; i < a.capacity; ++i) {
        Foo* f = &a.items[i];
        utest_assert(f->x == 0 && f->y == 0 && f->f == 0.0f, clean);
    }

    clean_and_ret(status, clean, arlfn(Foo, clean)(&a));
}

static int test_arl_back(void) {
    int status = 1;
    ArlOf(int) a = {0};

    utest_assert(arlfn(int, back)(NULL) == NULL, clean); /* NULL arl */
    utest_assert(arlfn(int, back)(&a)   == NULL, clean); /* empty */

    int v = 5;
    utest_assert(arlfn(int, append)(&a, &v), clean);
    int* b = arlfn(int, back)(&a);
    utest_assert(b != NULL && *b == 5, clean);
    utest_assert(b == arlfn(int, at)(&a, arl_len(&a) - 1), clean);

    v = 10; utest_assert(arlfn(int, append)(&a, &v), clean);
    v = 15; utest_assert(arlfn(int, append)(&a, &v), clean);
    b = arlfn(int, back)(&a);
    utest_assert(b != NULL && *b == 15, clean);

    /* after pop, back must move to the new last element */
    utest_assert(arlfn(int, pop)(&a), clean);
    b = arlfn(int, back)(&a);
    utest_assert(b != NULL && *b == 10, clean);

    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}

static int test_arl_reset_empty(void) {
    int status = 1;
    ArlOf(int) a = {0};
    arlfn(int, reset)(&a);
    utest_assert(a.len      == 0, clean);
    utest_assert(a.items    == NULL, clean);
    utest_assert(a.capacity == 0,    clean);
    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}

static int test_arl_reset_int(void) {
    int status = 1;
    ArlOf(int) a = {0};
    for (int i = 0; i < 10; ++i)
        utest_assert(arlfn(int, append)(&a, &i), clean);

    size_t cap_before = a.capacity;
    void*  buf_before = a.items;

    arlfn(int, reset)(&a);
    utest_assert(a.len == 0,             clean);
    utest_assert(a.capacity == cap_before, clean); /* buffer preserved */
    utest_assert(a.items    == buf_before, clean);

    int v = 99;
    utest_assert(arlfn(int, append)(&a, &v), clean);
    int* int_ptr = arlfn(int, at)(&a, 0);
    utest_assert(int_ptr, clean);
    utest_assert(*int_ptr == 99, clean);
    utest_assert(a.len == 1,                   clean);

    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}

static int test_arl_reset_clean(void) {
    int status = 1;
    ArlOf(cstr) a = {0};

    cstr s = "a"; utest_assert(arlfn(cstr, append)(&a, &s), clean);
    s = "b";      utest_assert(arlfn(cstr, append)(&a, &s), clean);
    s = "c";      utest_assert(arlfn(cstr, append)(&a, &s), clean);
    size_t cap_before = a.capacity;

    arlfn(cstr, reset)(&a);
    utest_assert(a.len == 0,             clean);
    utest_assert(a.items != NULL,        clean);
    utest_assert(a.capacity == cap_before, clean);

    s = "d";
    utest_assert(arlfn(cstr, append)(&a, &s), clean);
    cstr* cstr_ptr = arlfn(cstr, at)(&a, 0);
    utest_assert(cstr_ptr, clean);
    utest_assert(strcmp(*cstr_ptr, "d") == 0, clean);

    clean_and_ret(status, clean, arlfn(cstr, clean)(&a));
}

static int test_arl_remove_at(void) {
    int status = 1;
    ArlOf(int) a = {0};

    utest_assert(arlfn(int, remove_at)(NULL, 0) == -1, clean);
    utest_assert(arlfn(int, remove_at)(&a, 0)   == -1, clean); /* empty */
    utest_assert(arlfn(int, remove_at)(&a, SIZE_MAX) == -1, clean);

    for (int i = 0; i < 5; ++i)
        utest_assert(arlfn(int, append)(&a, &i), clean);

    /* remove first */
    utest_assert(arlfn(int, remove_at)(&a, 0) == 0, clean);
    utest_assert(a.len == 4, clean);
    utest_assert(*arlfn(int, at)(&a, 0) == 1, clean);
    utest_assert(*arlfn(int, at)(&a, 1) == 2, clean);
    utest_assert(*arlfn(int, at)(&a, 2) == 3, clean);
    utest_assert(*arlfn(int, at)(&a, 3) == 4, clean);
    utest_assert(arlfn(int, at)(&a, 4) == NULL, clean);

    /* remove middle */
    utest_assert(arlfn(int, remove_at)(&a, 1) == 0, clean);
    utest_assert(a.len == 3, clean);
    utest_assert(*arlfn(int, at)(&a, 0) == 1, clean);
    utest_assert(*arlfn(int, at)(&a, 1) == 3, clean);
    utest_assert(*arlfn(int, at)(&a, 2) == 4, clean);

    /* remove last (exercises ix == a->len-1 path, no memmove) */
    utest_assert(arlfn(int, remove_at)(&a, 2) == 0, clean);
    utest_assert(a.len == 2, clean);
    utest_assert(*arlfn(int, at)(&a, 0) == 1, clean);
    utest_assert(*arlfn(int, at)(&a, 1) == 3, clean);

    /* out of range */
    utest_assert(arlfn(int, remove_at)(&a, 5) == -1, clean);
    utest_assert(a.len == 2, clean);

    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}

static int test_arl_remove_at_single(void) {
    int status = 1;
    ArlOf(int) a = {0};
    int v = 7;
    utest_assert(arlfn(int, append)(&a, &v), clean);
    utest_assert(arlfn(int, remove_at)(&a, 0) == 0, clean);
    utest_assert(a.len == 0,           clean);
    utest_assert(arlfn(int, at)(&a, 0) == NULL, clean);
    utest_assert(arlfn(int, remove_at)(&a, 0) == -1, clean); /* now empty */
    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}

static int test_arl_remove_at_clean(void) {
    int status = 1;
    ArlOf(cstr) a = {0};

    cstr s = "a"; utest_assert(arlfn(cstr, append)(&a, &s), clean);
    s = "b";      utest_assert(arlfn(cstr, append)(&a, &s), clean);
    s = "c";      utest_assert(arlfn(cstr, append)(&a, &s), clean);

    /* middle element "b" freed */
    utest_assert(arlfn(cstr, remove_at)(&a, 1) == 0, clean);
    utest_assert(a.len == 2, clean);
    utest_assert(strcmp(*arlfn(cstr, at)(&a, 0), "a") == 0, clean);
    utest_assert(strcmp(*arlfn(cstr, at)(&a, 1), "c") == 0, clean);

    /* first element "a" freed */
    utest_assert(arlfn(cstr, remove_at)(&a, 0) == 0, clean);
    utest_assert(a.len == 1, clean);
    utest_assert(strcmp(*arlfn(cstr, at)(&a, 0), "c") == 0, clean);

    /* last element "c" freed */
    utest_assert(arlfn(cstr, remove_at)(&a, 0) == 0, clean);
    utest_assert(a.len == 0, clean);

    clean_and_ret(status, clean, arlfn(cstr, clean)(&a));
}

static int test_arl_begin_end_empty(void) {
    int status = 1;
    ArlOf(int) a = {0};
    utest_assert(arlfn(int, begin)(&a) == NULL, clean);
    utest_assert(arlfn(int, end)(&a)   == NULL, clean);
    utest_assert(arlfn(int, begin)(&a) == arlfn(int, end)(&a), clean);
    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}

static int test_arl_begin_end_after_reset(void) {
    int status = 1;
    ArlOf(int) a = {0};
    int v = 1;
    for (int i = 0; i < 5; ++i)
        utest_assert(arlfn(int, append)(&a, &v), clean);

    utest_assert(arlfn(int, begin)(&a) != arlfn(int, end)(&a), clean);
    utest_assert(arlfn(int, end)(&a) - arlfn(int, begin)(&a) == 5, clean);

    arlfn(int, reset)(&a);
    utest_assert(a.items != NULL, clean);          /* buffer preserved */
    utest_assert(arlfn(int, begin)(&a) == a.items, clean);
    utest_assert(arlfn(int, end)(&a)   == a.items, clean);
    utest_assert(arlfn(int, begin)(&a) == arlfn(int, end)(&a), clean);

    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}

static int test_arl_append_null(void) {
    int status = 1;
    int v = 1;
    utest_assert(arlfn(int, append)(NULL, &v) == NULL, clean);
    ArlOf(int) a = {0};
    utest_assert(arlfn(int, append)(&a, NULL) == NULL, clean);
    utest_assert(a.len      == 0, clean);
    utest_assert(a.items    == NULL, clean);
    utest_assert(a.capacity == 0,    clean);
    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}


static int test_arl_append_alias_realloc(void) {
    int status = 1;
    ArlOf(cstr) a = {0};

    /* Pin the capacity explicitly instead of relying on the growth policy. */
    const size_t cap = 8;
    utest_assert(arlfn(cstr, init_reserve)(&a, cap) == 0, clean);
    utest_assert(a.capacity == cap, clean);
    utest_assert(a.len      == 0,   clean);

    /* Fill exactly to capacity so the next append must realloc. */
    static const char* seed[] = {
        "alpha", "beta", "gamma", "delta",
        "epsilon", "zeta", "eta", "theta",
    };
    for (size_t i = 0; i < cap; ++i) {
        cstr s = (char*)seed[i];
        utest_assert(arlfn(cstr, append)(&a, &s) != NULL, clean);
    }
    utest_assert(a.len      == cap, clean);
    utest_assert(a.capacity == cap, clean);   /* next append reallocs */

    /* Grab a source pointer that lives *inside* the current buffer. */
    cstr* self = arlfn(cstr, at)(&a, 0);
    utest_assert(self != NULL, clean);
    utest_assert(strcmp(*self, seed[0]) == 0, clean);

    /* Append using the aliased pointer as source: this forces a realloc and
       exercises the fact that T_Cpy (strdup here) must run while the old
       buffer is still alive.  A naive implementation that frees the old
       buffer before copying the appended element would read freed memory
       here (undefined behaviour, detected by sanitizers). */
    cstr* res = arlfn(cstr, append)(&a, self);
    utest_assert(res != NULL, clean);
    utest_assert(a.len      == cap + 1, clean);
    utest_assert(a.capacity == 2 * cap, clean);   /* doubling on realloc */

    /* The appended element must be a *deep* copy of the original value. */
    utest_assert(*res != NULL, clean);
    utest_assert(strcmp(*res, seed[0]) == 0, clean);

    /* The original slot must be intact and point to a distinct allocation. */
    cstr* first = arlfn(cstr, at)(&a, 0);
    utest_assert(first != NULL, clean);
    utest_assert(strcmp(*first, seed[0]) == 0, clean);
    utest_assert(*first != *res, clean);

    clean_and_ret(status, clean, arlfn(cstr, clean)(&a));
}

static int test_arl_append_copy_fail_no_realloc(void) {
    int status = 1;
    ArlOf(cpyfail_int) a = {0};
    cpyfail_int v = 1;

    /* make room so the next append takes the fast path (no realloc) */
    utest_assert(arlfn(cpyfail_int, init_reserve)(&a, 4) == 0, clean);
    utest_assert(arlfn(cpyfail_int, append)(&a, &v) != NULL, clean);
    utest_assert(a.len == 1, clean);

    cpyfail_count = 1;                              /* make copy fail */
    utest_assert(arlfn(cpyfail_int, append)(&a, &v) == NULL, clean);
    utest_assert(a.len == 1,        clean);         /* unchanged */
    utest_assert(a.capacity == 4,   clean);
    utest_assert(*arlfn(cpyfail_int, at)(&a, 0) == 1, clean);

    clean_and_ret(status, clean, arlfn(cpyfail_int, clean)(&a));
}

static int test_arl_append_copy_fail_realloc(void) {
    int status = 1;
    ArlOf(cpyfail_int) a = {0};
    cpyfail_int v = 1;

    /* exactly fill capacity so the next append hits the realloc path */
    utest_assert(arlfn(cpyfail_int, init_reserve)(&a, 4) == 0, clean);
    for (int i = 0; i < 4; ++i)
        utest_assert(arlfn(cpyfail_int, append)(&a, &v) != NULL, clean);
    utest_assert(a.len == 4 && a.capacity == 4, clean);

    void* buf_before = a.items;

    cpyfail_count = 1;
    utest_assert(arlfn(cpyfail_int, append)(&a, &v) == NULL, clean);

    /* old buffer must be preserved, all elements intact */
    utest_assert(a.len == 4,             clean);
    utest_assert(a.capacity == 4,        clean);
    utest_assert(a.items == buf_before,  clean);
    for (size_t i = 0; i < 4; ++i)
        utest_assert(*arlfn(cpyfail_int, at)(&a, i) == 1, clean);

    clean_and_ret(status, clean, arlfn(cpyfail_int, clean)(&a));
}

static int test_arl_at_null(void) {
    int status = 1;
    utest_assert(arlfn(int, at)(NULL, 0) == NULL, clean);
    clean_and_ret(status, clean, (void)0);
}

static int test_arl_find_null(void) {
    int status = 1;
    ArlOf(int) a = {0};
    int v = 1;
    utest_assert(arlfn(int, append)(&a, &v), clean);

    utest_assert(arlfn(int, find)(NULL, &v) == NULL, clean);
    utest_assert(arlfn(int, find)(&a,  NULL) == NULL, clean);

    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}


static int test_arl_pop_int(void) {
    int status = 1;
    ArlOf(int) a = {0};

    utest_assert(!arlfn(int, pop)(NULL), clean);  /* NULL arl */
    utest_assert(!arlfn(int, pop)(&a),   clean);  /* empty   */

    int v = 1;
    utest_assert(arlfn(int, append)(&a, &v), clean);
    size_t cap_before = a.capacity;
    void*  buf_before = a.items;

    utest_assert(arlfn(int, pop)(&a), clean);
    utest_assert(a.len == 0,             clean);
    utest_assert(a.capacity == cap_before, clean); /* buffer preserved */
    utest_assert(a.items    == buf_before, clean);
    utest_assert(!arlfn(int, pop)(&a), clean);     /* empty again */

    for (int i = 0; i < 5; ++i)
        utest_assert(arlfn(int, append)(&a, &i), clean);

    utest_assert(arlfn(int, pop)(&a), clean);
    utest_assert(a.len == 4,           clean);
    utest_assert(*arlfn(int, back)(&a) == 3, clean);
    utest_assert(arlfn(int, at)(&a, 4) == NULL, clean);
    utest_assert(*arlfn(int, at)(&a, 3) == 3, clean);

    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}

static int test_arl_pop_clean(void) {
    int status = 1;
    ArlOf(cstr) a = {0};

    cstr s = "hello";
    utest_assert(arlfn(cstr, append)(&a, &s), clean);

    /* pop must invoke T_Clean (frees the strdup'd string). */
    utest_assert(arlfn(cstr, pop)(&a), clean);
    utest_assert(a.len == 0, clean);
    utest_assert(!arlfn(cstr, pop)(&a), clean);   /* empty again */

    /* container reusable */
    s = "world";
    utest_assert(arlfn(cstr, append)(&a, &s), clean);
    cstr* cstr_ptr = arlfn(cstr, at)(&a, 0);
    utest_assert(cstr_ptr, clean);
    utest_assert(strcmp(*cstr_ptr, "world") == 0, clean);

    clean_and_ret(status, clean, arlfn(cstr, clean)(&a));
}

static int test_arl_pop_after_reset(void) {
    int status = 1;
    ArlOf(int) a = {0};
    int v = 1;
    utest_assert(arlfn(int, append)(&a, &v), clean);
    arlfn(int, reset)(&a);                     /* len=0, items != NULL */
    utest_assert(!arlfn(int, pop)(&a), clean); /* must not crash */
    clean_and_ret(status, clean, arlfn(int, clean)(&a));
}


int main(void) {
    int failures = arl_not_found()
        + test_arl_1()
        + test_arl_2()
        + test_arl_string()
        + test_arl_find_int()
        + test_arl_find_string()
        + test_arl_it()
        + test_arl_find_str()
        + test_arl_init_reserve_success()
        + test_arl_init_reserve_invalid()
        + test_arl_init_reserve_overflow()
        + test_arl_init_reserve_zeroed()
        + test_arl_back()
        + test_arl_pop_int()
        + test_arl_pop_clean()
        + test_arl_pop_after_reset()
        + test_arl_reset_empty()
        + test_arl_reset_int()
        + test_arl_reset_clean()
        + test_arl_remove_at()
        + test_arl_remove_at_single()
        + test_arl_remove_at_clean()
        + test_arl_begin_end_empty()
        + test_arl_begin_end_after_reset()
        + test_arl_append_null()
        + test_arl_append_alias_realloc()
        + test_arl_append_copy_fail_no_realloc()
        + test_arl_append_copy_fail_realloc()
        + test_arl_at_null()
        + test_arl_find_null()
        ;

	if (failures) {
		fprintf(stderr, "%d test%s failed\n", failures, (failures == 1 ? "" : "s"));
	} else {
		printf("%s: Tests Ok!\n", __FILE__);

	}
	return failures;
}
