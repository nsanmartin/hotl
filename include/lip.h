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

/*
 * Lip (Linear probing hash map)
 *
 * Lip: EntryT, VT, LipHash, T_Cmp, LipKTCpy -> LipOf(EntryT,VT)
 * ---
 *
 * Methods:
 * --------
 *
 *  + init:       LipOf(K,V)*, LipInitArgs -> int
 *  + clean_entry LipOf(K,V)*, EntryT*     -> void
 *  + del:        LipOf(K,V)*, K*          -> int 
 *  + clean:      LipOf(K,V)*              -> int 
 *
 * */


#include <stdbool.h>

#include <hotl.h>


#ifndef LipKT
#error "Template type LipKT undefined"
#endif

#ifndef EntryT
#error "Template type EntryT undefined"
#endif

#ifndef LipKTCmp
#define LipKTCmp(S1, S2) hotl_compare_bytes(S1, S2, sizeof(LipKT))
#endif // LipKTCmp

#ifndef LipKTCpy
#define LipKTCpy(Dst, Src) hotl_copy_bytes(Dst, Src, sizeof(LipKT))
#endif // LipKTCpy


static inline void
Fun(clean_entry_key)(EntryT* e) {
#ifdef LipKTClean
    LipKTClean(&e->k);
#endif //LipKTClean
    memset(&e->k,0,sizeof e->k);
}

static inline void
Fun(clean_entry)(EntryT* e) {
    Fun(clean_entry_key)(e);
#ifdef LipVTClean
    LipVTClean(&e->v);
#endif //LipVTClean
}

#define Hotl_Buf_T EntryT
/* We don't #define Hotl_Buf_T_Clean. Lip will clean the entries but only no zero ones.
*/
#include <buf.h>

#define lipsz(L) ((L)->table.len)
#define liptab(L) (&(L)->table)



typedef struct LipType {
    /* If a type's zero coincides with plain zero we nees to distinguish
     * it from empty slot */
    size_t attempts;
    size_t inserts;
    EntryT* zero;
    BufOf(EntryT) table;
} LipType;

static inline EntryT* Fun(__get_entry)(LipType* l, LipKT* k);
static inline EntryT* Fun(__insert)(LipType* l, LipKT* k, bool found[1]);

static inline int
Fun(init)(LipType* l, LipInitArgs p) {
    p.attempts = p.attempts ? p.attempts : LipMaximumAttempts;
    p.sz = p.sz ? p.sz : LipDefaultSize;
    l->attempts = p.sz < p.attempts ? p.sz : p.attempts;
    l->inserts = 0;
    l->zero = NULL;
    return buffn(EntryT, calloc)(liptab(l), p.sz)
        ? 0
        : -1; /* buf calloc returns NULL on error */
}

static inline int
Fun(is_zero)(LipKT* k) { return LipKTCmp(k, &(LipKT){0}) == 0; }

#ifndef LipHash
#define LipHash(S) hotl_djb2_k33((char*)S, sizeof(LipKT))
#endif // LipHash

/*
 * return value:
 * + if value is found, `found` is set to true and a ptr returned
 * + if value is not found, `found` is set to false and a ptr to
 *   the entry were it should be returned.
 * + if nmovs >= attempts, found is set to false en NULL is returned
 */
static inline EntryT*
Fun(__find)(LipType* l, LipKT* k, bool found[1]) {
    if (!l->table.len) { *found = false; return NULL; }
    size_t h = LipHash(k);
    size_t nmovs = 0;
    while (nmovs++ < l->attempts) {
        EntryT* e = &l->table.items[h % l->table.len];
        if (l->zero != e && LipKTCmp(&e->k, &(LipKT){0}) == 0) {
            *found = false; return e;                               /* Ok */
        }
        if (LipKTCmp(k, &e->k) == 0) { *found = true; return e; }   /* Ok */
        h = (h + 1);
    }
    *found = false;
    return NULL;                                                    /* Ok */
}



static inline int
Fun(__dup)(LipType* l) {
    const size_t n = buflen(liptab(l));
    const size_t nX2 = n + n;
    if (nX2 < n) return -1;                                 /* size_t overflow */

    const size_t old_inserts = l->inserts;
    const size_t old_attempts = l->attempts;
    EntryT* old_zero     = l->zero;
    EntryT zero_entry    = (EntryT){0};

    if (old_zero != NULL) {
        EntryT* ent = Fun(__get_entry)(l, &(LipKT){0});
        if (!ent) return -1;                                /* ERROR: expecing zero */
        zero_entry = *ent;
    }

    BufOf(EntryT) t0 = *liptab(l);
    *(liptab(l))     = (BufOf(EntryT)){0};
    const size_t attempts  = nX2 < LipMaximumAttempts ? nX2 : LipMaximumAttempts;
    if (Fun(init)(l,(LipInitArgs){.sz=nX2,.attempts=attempts}))
        goto Fail;

    l->inserts = old_inserts;

    if (old_zero != NULL) {
        bool found;
        l->zero = Fun(__insert)(l, &(LipKT){0}, &found);
        if (!l->zero)
            goto Fail;                                      /* __insert ERROR */
        l->inserts -= 1;
        *l->zero    = zero_entry;
        zero_entry  = (EntryT){0};
    }

    EntryT* it  = buffn(EntryT,begin)(&t0);
    EntryT* end = buffn(EntryT,end)(&t0);
    for(; it != end; ++it) {
        if (!Fun(is_zero)(&it->k)) {
            bool found;
            EntryT* e = Fun(__find)(l,&it->k,&found);
            if (!e || found)
                goto Fail;                                  /* __find ERROR or duplicated entry ERROR */
            memmove(e, it, sizeof(EntryT));
        }
    }

    /* We 'move' the pointers/bytes, so no cleanup. */
    free((void*)t0.items);
    return 0;                                               /* Ok */
Fail:
    if (old_zero != NULL) l->zero = old_zero;
    else l->zero = NULL;
    l->inserts   = old_inserts;
    l->attempts  = old_attempts;
    free(liptab(l)->items);
    *(liptab(l))     = t0;
    return -1;
}

/* inserts key and return the entry. On error return NULL */
static inline EntryT*
Fun(__insert)(LipType* l, LipKT* k, bool found[1]) {
    *found = false;
    EntryT* e = Fun(__find)(l, k, found);
    if (!e && *found) return NULL;                     /* __find ERROR */
    size_t max_doubling_allowed = 8;
    while (!e && !*found) {
        if (max_doubling_allowed-- == 0) return NULL;  /* Too many doublings */
        if (Fun(__dup)(l)) { return NULL; }            /* __dup ERROR */
        e = Fun(__find)(l, k, found);
        if (!e && *found) return NULL;                 /* __find ERROR */
    }
    if (!e) return NULL;                               /* __find ERROR (redundant check) */

    const bool is_zero = Fun(is_zero)(k);
    if (is_zero) {
        *found  = l->zero != NULL;
        l->zero = e;
    }

    if (!*found) {
        if (LipKTCpy(&e->k, k)) {                      /* LipKTCpy ERROR */
            if (is_zero) l->zero = NULL;
            return NULL;              
        }
        ++l->inserts;
    }
    return e;                                          /* Ok */
} 


static inline EntryT*
Fun(__get_entry)(LipType* l, LipKT* k) {
    if (Fun(is_zero)(k)) return l->zero;

    bool found = 0;
    EntryT* e = Fun(__find)(l, k, &found);
    if (found && e) return e;
    return NULL;
}


static inline int
Fun(del)(LipType* l, LipKT* k) {
    size_t hole = 0;
    EntryT* e = NULL;

    if (Fun(is_zero)(k)) {
        if (!l->zero) return -1;                  /* CLIENT ERROR: cannot delete zero */
        e = l->zero;
        l->zero = NULL;
    } else  {

        bool found = false;
        e          = Fun(__find)(l, k, &found);
        if (!e || !found || !l->table.len)
            return -1;                            /* CLIENT ERROR: not found */
    }

    hole        = (size_t)(e - l->table.items);
    l->inserts -= 1;
    Fun(clean_entry)(e);

    if (l->table.len <= 1) return 0;
    size_t scan = (hole + 1) % l->table.len;
    while (scan != hole) {
        EntryT* cur = &l->table.items[scan];
        if ((l->zero != cur) && (Fun(is_zero)(&cur->k))) // it is empty
            break;

        size_t home = LipHash(&cur->k) % l->table.len;
        if (hotl_index_in_circular_range(home, hole, scan, l->table.len)) {
            if (l->zero == cur) {
                l->zero = &l->table.items[hole];
            }
            memmove(&l->table.items[hole], cur, sizeof(EntryT));
            memset(cur,0,sizeof *cur);
            hole = scan;
        }

        scan = (scan + 1) % l->table.len;
    }

    return 0;                                     /* Ok */
}


static inline EntryT*
Fun(entry_next)(LipType* l, EntryT* it) {
    EntryT* end = buffn(EntryT,end)(liptab(l));
    if (it == end) return it;
    for (++it; it != end; ++it) {
        if (it == l->zero) return it;
        else if (!Fun(is_zero)(&it->k)) return it;
    }
    return it;
}


static inline EntryT*
Fun(entry_begin)(LipType* l) {
    EntryT* it  = buffn(EntryT,begin)(liptab(l));
    EntryT* end = buffn(EntryT,end)(liptab(l));
    for (; it != end; ++it) {
        if (it == l->zero) return it;
        else if (!Fun(is_zero)(&it->k)) return it;
    }
    return it;
}


static inline EntryT*
Fun(entry_end)(LipType* l) { return buffn(EntryT,end)(liptab(l)); }



static inline void
Fun(clean)(LipType*l) {
    for (EntryT* it = Fun(entry_begin)(l); it != Fun(entry_end)(l); it = Fun(entry_next)(l, it)) {
        Fun(clean_entry)(it);
    }
    buffn(EntryT, clean)(liptab(l));
    l->zero    = NULL;
    l->inserts = 0;
}

#undef LipHash 
#undef LipKTCmp
#undef LipKTCpy
#undef LipKTClean
