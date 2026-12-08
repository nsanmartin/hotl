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
 * Lip (Linear probing hash set)
 *
 * Lip: Hotl_LipSet_T, Hotl_LipSet_Hash, Hotl_LipSet_T_Cmp, Hotl_LipSet_T_Cpy, Hotl_LipSet_T_Clean -> LipOf(T)
 * ---
 *
 *
 *  From lip.h:
 *  ----------
 *  + init:       LipOf(K)*, LipInitArgs -> int
 *  + clean_entry LipOf(K)*, EntryT*     -> void
 *  + del:        LipOf(K)*, K*          -> int 
 *  + clean:      LipOf(K)*              -> int 
 *
 *  From lipset.h:
 *  -------------
 *  + find:       LipOf(K)*, K*          -> K*
 *  + insert:     LipOf(K)*, K*          -> int (-1 on error, 0 if new, 1 if existed)
 * */

#include <hotl.h>

#ifdef LipKT
#error "LipKT internal symbol should not be defined"
#endif
/* Required param */
#ifndef Hotl_LipSet_T
#error "Template type Hotl_LipSet_T undefined"
#endif
#define LipKT      Hotl_LipSet_T
/* Optional Params */
#ifdef LipKTCmp
#error "LipKTCmp internal symbol should not be defined"
#endif
#ifdef Hotl_LipSet_T_Cmp
#define LipKTCmp Hotl_LipSet_T_Cmp
#endif 

#ifdef LipKTCpy
#error "LipKTCpy internal symbol should not be defined"
#endif
#ifdef Hotl_LipSet_T_Cpy
#define LipKTCpy Hotl_LipSet_T_Cpy
#endif 

#ifdef LipKTClean
#error "LipKTClean internal symbol should not be defined"
#endif
#ifdef Hotl_LipSet_T_Clean 
#define LipKTClean Hotl_LipSet_T_Clean
#endif // LipKTClean

#ifdef LipHash
#error "LipHash internal symbol should not be defined"
#endif
#ifdef Hotl_LipSet_Hash
#define LipHash Hotl_LipSet_Hash
#endif 
/* end of parameters */

#define EntryT     LipSetEntryOf(LipKT)
#define Fun(FName) lipsetfn(LipKT,FName)
#define LipType    LipOf(LipKT)
typedef struct { LipKT k; } EntryT;
#include <lip.h>

//TODO0: return const type
static inline LipKT*
Fun(find)(LipType* l, LipKT* k) {
    EntryT* ent = Fun(__get_entry)(l,k);
    if (ent) return &ent->k;                          /* Ok: found */
    return NULL;                                      /* Ok: not found */
}


static inline int
Fun(insert)(LipType* l, LipKT* k) {
    bool found;
    EntryT* ent = Fun(__insert)(l, k, &found);
    if (!ent) return -1;                        /* __insert ERROR */
    return found ? 1 : 0;                                   /* Ok */
}



/* END */
#undef LipKT
#undef LipType
#undef EntryT
#undef Fun

/* Clear required parameter */
#undef Hotl_LipSet_T
/* Clear optional parameters */
#ifdef Hotl_LipSet_Hash
#undef Hotl_LipSet_Hash
#endif

#ifdef Hotl_LipSet_T_Cmp
#undef Hotl_LipSet_T_Cmp
#endif

#ifdef Hotl_LipSet_T_Cpy
#undef Hotl_LipSet_T_Cpy
#endif

#ifdef Hotl_LipSet_T_Clean
#undef Hotl_LipSet_T_Clean
#endif
