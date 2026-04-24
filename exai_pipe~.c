#include "exai_data.h"

static t_class *exai_pipe_class;

typedef struct _exai_pipe {
    t_object x_obj;
    t_float x_f;
    int x_row;
    t_exai_heap *linked_heap;
    t_outlet *outlets[4]; 
} t_exai_pipe;

static t_int *exai_pipe_perform(t_int *w) {
    t_exai_pipe *x = (t_exai_pipe *)(w[1]);
    t_sample *out1 = (t_sample *)(w[2]);
    t_sample *out2 = (t_sample *)(w[3]);
    t_sample *out3 = (t_sample *)(w[4]);
    t_sample *out4 = (t_sample *)(w[5]);
    int n = (int)(w[6]);

    float v1 = 0, v2 = 0, v3 = 0, v4 = 0;

    if (x->linked_heap && x->linked_heap->matrix) {
        int cols = x->linked_heap->columns;
        int row_start = x->x_row * cols;

        // Check bounds and grab first 4 columns
        if (row_start + 3 < (x->linked_heap->rows * cols)) {
            v1 = x->linked_heap->matrix[row_start + 0];
            v2 = x->linked_heap->matrix[row_start + 1];
            v3 = x->linked_heap->matrix[row_start + 2];
            v4 = x->linked_heap->matrix[row_start + 3];
        }
    }

    while (n--) {
        *out1++ = v1;
        *out2++ = v2;
        *out3++ = v3;
        *out4++ = v4;
    }

    return (w + 7);
}

static void exai_pipe_dsp(t_exai_pipe *x, t_signal **sp) {
    // sp[0] is the dummy input from CLASS_MAINSIGNALIN
    // sp[1-4] are the 4 signal outlets
    dsp_add(exai_pipe_perform, 6, x, 
            sp[1]->s_vec, sp[2]->s_vec, sp[3]->s_vec, sp[4]->s_vec, 
            sp[0]->s_n);
}

static void exai_pipe_link(t_exai_pipe *x, t_symbol *s) {
    t_pd *found = pd_findbyclass(s, exai_heap_class);
    if (found) {
        x->linked_heap = (t_exai_heap *)found;
        post("exai_pipe~: linked to heap '%s'", s->s_name);
    } else {
        pd_error(x, "exai_pipe~: could not find heap '%s'", s->s_name);
    }
}

static void exai_pipe_set_row(t_exai_pipe *x, t_floatarg f) {
    x->x_row = (int)f;
}

static void *exai_pipe_new(t_floatarg f) {
    t_exai_pipe *x = (t_exai_pipe *)pd_new(exai_pipe_class);
    x->x_row = (int)f;
    x->linked_heap = NULL;
    
    // Initialize the 4 signal outlets stored in our struct array
    for (int i = 0; i < 4; i++) {
        x->outlets[i] = outlet_new(&x->x_obj, &s_signal);
    }
    
    return (void *)x;
}

void exai_pipe_setup(void) {
    exai_pipe_class = class_new(gensym("exai_pipe~"),
        (t_newmethod)exai_pipe_new, 0,
        sizeof(t_exai_pipe), CLASS_DEFAULT, A_DEFFLOAT, 0);
    
    class_addmethod(exai_pipe_class, (t_method)exai_pipe_link, 
        gensym("link"), A_SYMBOL, 0);
    class_addmethod(exai_pipe_class, (t_method)exai_pipe_set_row, 
        gensym("row"), A_FLOAT, 0);
    class_addmethod(exai_pipe_class, (t_method)exai_pipe_dsp, 
        gensym("dsp"), A_CANT, 0);
    
    CLASS_MAINSIGNALIN(exai_pipe_class, t_exai_pipe, x_f);
}



