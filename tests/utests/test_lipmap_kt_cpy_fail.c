/* Tests for LipKTCpy failure inside __insert(), reached through set().
 *
 * Non-zero keys: the slot is reused, inserts is not incremented, get
 * returns NULL.  These should pass.
 *
 * Zero key: __insert() writes l->zero = e BEFORE calling LipKTCpy, so a
 * failed copy leaves l->zero dangling at a half-written entry.  That is
 * a KNOWN BUG (not fixed by patch.txt; the fix belongs in lip.h).
 */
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


/* Zero key: __insert() sets l->zero before calling LipKTCpy, so on
   failure l->zero points at a half-written entry.  Currently the map
   believes the zero key exists. */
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

    /* KNOWN BUG: l->zero should be NULL after a failed zero-key insert
       (same pattern as the VT_Cpy fix).  Currently set to the broken
       entry, so get(0) returns a pointer to an uninitialised value. */
    utest_assert(x->zero == NULL, clean);       /* will fail until fixed */
    utest_assert(!lipfn(int,int,get)(x, &k), clean); /* likewise */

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