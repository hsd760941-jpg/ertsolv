#ifndef ERTSOLV_REFS_H
#define ERTSOLV_REFS_H

#define ERT_REF_COUNT 2

typedef struct {
    const char *tag;
    const char *title_ar;
    const char *title_en;
    const char * const *lines;
    const char * const *lines_en;
    int line_count;
} ErtRef;

const ErtRef *ert_get_ref(int idx);

#endif /* ERTSOLV_REFS_H */
