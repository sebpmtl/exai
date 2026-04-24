#define _CRT_SECURE_NO_WARNINGS
#include "exai_data.h"


t_class *exai_heap_class;


static void exai_heap_read(t_exai_heap *x, t_symbol *s) {
    const char *filename = s->s_name;
    FILE *fp = fopen(filename, "r"); // Use standard C file opening
    
    if (!fp) {
        pd_error(x, "exai_heap: could not open file %s", filename);
        return;
    }

    // Allocation logic (keeping your 512 size for now)
    x->columns = 4;
    x->rows = 128;
    if (x->matrix) freebytes(x->matrix, sizeof(float) * 512);
    x->matrix = (float *)getbytes(sizeof(float) * 512);

    int i = 0;
    // Read floats from the file until we hit 512 or the end of the file
    while (i < 512 && fscanf(fp, "%f,", &x->matrix[i]) == 1) {
        i++;
    }

    fclose(fp);
    post("exai_heap: read %d values from %s", i, filename);
}static void *exai_heap_new(t_symbol *s) {
    t_exai_heap *x = (t_exai_heap *)pd_new(exai_heap_class);
    x->x_name = s;
    x->matrix = NULL;
    x->columns = 0;
    x->rows = 0;
    pd_bind(&x->x_obj.ob_pd, x->x_name);
    return (void *)x;
}

static void exai_heap_free(t_exai_heap *x) {
    pd_unbind(&x->x_obj.ob_pd, x->x_name);
    if (x->matrix) freebytes(x->matrix, sizeof(float) * x->columns * x->rows);
}

void exai_heap_setup(void) {
    exai_heap_class = class_new(gensym("exai_heap"),
        (t_newmethod)exai_heap_new, (t_method)exai_heap_free,
        sizeof(t_exai_heap), CLASS_DEFAULT, A_SYMBOL, 0);
    class_addmethod(exai_heap_class, (t_method)exai_heap_read, 
        gensym("read"), A_SYMBOL, 0);
}


