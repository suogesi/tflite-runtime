#ifndef TENSOR_H
#define TENSOR_H

#include "type/array.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct {
  size_t id;
  array_i32_t shape;
  void *buffer;
  bool calculated;
} tensor_t;

#endif /* TENSOR_H */
