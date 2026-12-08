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

#define Hotl_LipSet_T int
#include <lipset.h>

/* Empty table: begin == end. */
static int test_0(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=4});
    utest_assert(!err, clean);

    utest_assert(lipfn(int,entry_begin)(x) == lipfn(int,entry_end)(x), clean);

    status = 0;
clean:
    lipfn(int,clean)(x);
    return status;
}

/* N inserted non-zero keys: iteration yields exactly N entries. */
static int test_1(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=16});
    utest_assert(!err, clean);

    for (int i = 1; i <= 5; ++i) {
        err = lipfn(int,insert)(x, &i);
        utest_assert(!err, clean);
    }

    int count = 0;
    for (LipEntryOf(int)* e = lipfn(int,entry_begin)(x);
         e != lipfn(int,entry_end)(x);
         e  = lipfn(int,entry_next)(x, e))
        ++count;
    utest_assert(count == 5, clean);

    status = 0;
clean:
    lipfn(int,clean)(x);
    return status;
}

/* Zero entry must be visible through iteration. */
static int test_2(void) {
    int status = 1;
    LipOf(int)* x = &(LipOf(int)){0};
    int err = lipfn(int,init)(x, (LipInitArgs){.sz=8});
    utest_assert(!err, clean);

    int k0 = 0;
    err = lipfn(int,insert)(x, &k0);
    utest_assert(!err, clean);
    for (int i = 1; i <= 3; ++i) {
        err = lipfn(int,insert)(x, &i);
        utest_assert(!err, clean);
    }

    int count = 0, seen_zero = 0;
    for (LipEntryOf(int)* e = lipfn(int,entry_begin)(x);
         e != lipfn(int,entry_end)(x);
         e  = lipfn(int,entry_next)(x, e)) {
        ++count;
        if (e->k == 0) seen_zero = 1;
    }
    utest_assert(count == 4, clean);
    utest_assert(seen_zero,  clean);

    status = 0;
clean:
    lipfn(int,clean)(x);
    return status;
}

int main(void) {
    int failures = test_0() + test_1() + test_2();
    if (failures)
        fprintf(stderr, "%d test%s failed\n", failures, failures == 1 ? "" : "s");
    else
        printf("%s: Tests Ok!\n", __FILE__);
    return failures;
}
