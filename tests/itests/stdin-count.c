/* Copyright (C) 2026 Nicolas San Martin

Copying and distribution of this file, with or without modification,
are permitted in any medium without royalty provided the copyright
notice and this notice are preserved.  This file is offered as-is,
without any warranty.*/

#include <limits.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#include <lipmap-string-size_t.h>
#include <util.h>

#ifndef buf_foreach__
#define buf_foreach__(T,Col,It) \
    for (T* It = buffn(T,begin)(Col) ; It < buffn(T,end)(Col) ; ++It)
#endif

#ifndef arl_foreach__
#define arl_foreach__(T,Col,It) \
    for (T* It = arlfn(T,begin)(Col) ; It < arlfn(T,end)(Col) ; ++It)
#endif

static int entry_compare(const void* a, const void* b) {
    const string* sa = a;
    const string* sb = b;

    size_t len = sa->len <= sb->len ? sa->len : sb->len;
    int r = memcmp(sa->s, sb->s, len);
    if (r) { return r; }
    if ( sa->len == sb->len ) return 0;
    if ( sa->len < sb->len ) return -1;
    return 1;
}

#define mkstring(Items, Len) (string){.s=line, .len=(size_t)(wend-line)}

static int process_line(LipOf(string,size_t)* lip, char* line, size_t* ncopies, ArlOf(string)* copies) {
    size_t zero = 0;
    line = skip_space(line);

    while (*line) {
        char* wend = next_space(line);
        if (wend > line) {
            size_t* v = lipfn(string,size_t,get_or_set)(
                lip,
                &mkstring(line,wend-line),
                &zero
            );
            if (!v) { puts("Error aborting"); return -1; }
            if (!*v && ncopies && *ncopies && copies) {
                *ncopies -= 1;
                string tmp = mkstring(line,wend-line);
                if (!arlfn(string,append)(copies,&tmp)) {
                    puts("Error arl append, aborting"); return -1;
                }
            }
            *v = *v + 1;
            line = skip_space(wend);
        }
    }
    return 0;
}

static int fill_table(LipOf(string,size_t)* lip, size_t* ncopies, ArlOf(string)* copies) {
    char* line = 0x0;
    size_t n = 0;
    ssize_t nread = 0;
    while ((nread = getline(&line, &n, stdin)) != -1) {

        if (line && process_line(lip, line, ncopies, copies)) {
            puts("Error aborting"); free(line); return -1;
        }
    }
    free(line);
    return 0;
}


static int run(size_t initial_capacity, bool sort) {
    LipOf(string,size_t)* ht = &(LipOf(string,size_t)){0};
    int err = lipfn(string,size_t,init)(
        ht, (LipInitArgs){.sz=initial_capacity,.attempts=256}
    );

    if(err) { perror("lip init error"); return -1;}

    err = fill_table(ht, NULL, NULL);
    if (err) { return -1; }
    typeof(lip_buf(ht))* buf = &lip_buf(ht);

    if (sort) {
        qsort(buf->items, buf->len, sizeof(*buf->items), entry_compare);
    }

    LipEntryOf(string,size_t)* it = buffn(LipEntryOf(string,size_t),begin)(buf);
    LipEntryOf(string,size_t)* end = buffn(LipEntryOf(string,size_t),end)(buf);

    for (; it != end; ++it) {
        if (it->k.s) {
            fwrite(it->k.s, 1, it->k.len, stdout);
            printf(" -> %ld\n", it->v);
        }
    }

    lipfn(string,size_t,clean)(ht);
    return 0;
}


static int run2(size_t initial_capacity, long unsigned deleting) {
    int res = 0;
    LipOf(string,size_t)* ht = &(LipOf(string,size_t)){0};
    if (lipfn(string,size_t,init)(ht, (LipInitArgs){.sz=initial_capacity,.attempts=256})) {
        perror("lip init error"); res = 1; goto Clean;
    }

    ArlOf(string) to_delete = (ArlOf(string)){0};
    if (fill_table(ht,&deleting,&to_delete)) { res = -1; goto Clean; }

    arl_foreach__(string,&to_delete,it) {
        if(lipfn(string,size_t,del)(ht,it)) {
            perror("lip del error"); res = -1; goto Clean;
        }
    }

    typeof(lip_buf(ht))* buf = &lip_buf(ht);
    buf_foreach__(LipEntryOf(string,size_t),buf,it) {
        if (it->k.s) {
            fwrite(it->k.s, 1, it->k.len, stdout);
            printf(" -> %ld\n", it->v);
        }
    }

Clean:
    lipfn(string,size_t,clean)(ht);
    arlfn(string,clean)(&to_delete);
    return res;
}

int main(int argc, char* argv[]) {
    if (argc > 3) {
        printf(
            "usage %s [INITIAL CAPACITY] [del]\n"
            "Prints the words and their frequency. Uses hotl lip.",
            argv[0]
        );
        return 0;
    }

    long unsigned CAPACITY = 200;
    long unsigned DELETING = 0;
    if (argc >= 2) { 
        errno = 0;
        CAPACITY = strtoul(argv[1], 0, 0);
        if (errno) fprintf(stderr, "bad arg, expecting CAPACITY (a num)\n");
    } 
    if (argc == 3) {
         DELETING = strtoul(argv[2], 0, 0); 
        if (errno) fprintf(stderr, "bad arg, expecting DELETING (a num)\n");
        printf("DELETING %ld\n", DELETING);
        run2(CAPACITY, DELETING);
    } else {
        run(CAPACITY, false);
    }
}

