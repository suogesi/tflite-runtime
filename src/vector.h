#ifndef VECTOR_H
#define VECTOR_H

#include <stddef.h>
#include <stdint.h>

typedef struct vector {
  size_t len;
  size_t location;
} vector_t;

size_t vector_index(const uint8_t model[], vector_t vector, size_t i);

#endif /* VECTOR_H */
