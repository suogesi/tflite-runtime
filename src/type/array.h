#ifndef ARRAY_H
#define ARRAY_H

#include <stddef.h>
#include <stdint.h>

typedef struct array_i32 {
  size_t len;
  size_t location;
} array_i32_t;

int32_t array_i32_index(const uint8_t model[], array_i32_t array, size_t i);

#endif /* ARRAY_H */
