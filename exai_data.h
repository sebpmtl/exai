#ifndef EXAI_DATA_H
#define EXAI_DATA_H

#include "m_pd.h"

    typedef struct _exai_heap {
  t_object x_obj;
  t_symbol *x_name;
  float *matrix;
  int columns;
  int rows;
} t_exai_heap;

extern t_class *exai_heap_class;


#endif

