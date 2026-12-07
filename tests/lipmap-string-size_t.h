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
 * The string type is the pair size_t (len) char* (c string)
 */

#ifndef _LIP_STRING_SIZE_T__
#define _LIP_STRING_SIZE_T__

#include <hotl.h>
typedef struct { size_t len; char* s; } string;




static inline int stringp_compare(string* s1, string* s2) {
    if (s1->s == s2->s) { return 0; }
    int null = -(s1->s == 0) | (s2->s == 0);
    if (null) return null;

    size_t len = s1->len <= s2->len ? s1->len : s2->len;
    for (size_t i = 0; i < len; ++i) {
        if (s1->s[i] != s2->s[i]) { return s1->s[i] - s2->s[i]; }
    }
    if ( s1->len == s2->len ) return 0;
    if ( s1->len < s2->len ) return -1;
    return 1;
}

static inline int stringp_copy(string* dest, const string* src) {
    if (dest->s) { return -1; }
    dest->s = malloc(src->len);
    if (!dest->s) { return -1; }
    memcpy((void*)dest->s, src->s, src->len);
    dest->len = src->len;
    return 0;
}
static inline size_t stringp_hash(string* s) {
    return hotl_djb2_k33(s->s, s->len);
}

static inline void string_free(string* s) {  if(s) free(s->s); *s = (string){0}; }

#define Hotl_LipMap_KT string
#define Hotl_LipMap_VT size_t
#define Hotl_LipMap_KT_Cmp       stringp_compare
#define Hotl_LipMap_KT_Cpy       stringp_copy
#define Hotl_LipMap_KT_Clean     string_free
#ifndef Hotl_LipMap_K_Hash
#define Hotl_LipMap_K_Hash stringp_hash
#endif
#include <lipmap.h>


#define Hotl_Arl_T           string
#define Hotl_Arl_T_Cpy       stringp_copy
#define Hotl_Arl_T_Clean     string_free
#include <arl.h>
#endif // _LIP_STRING_SIZE_T__
