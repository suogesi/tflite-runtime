#ifndef FIELD_H
#define FIELD_H

#include "type.h"
#include <stddef.h>
#include <stdint.h>

typedef struct field {
  type_t type;
  size_t offset;
  union {
    int8_t i8;
    int32_t i32;
    uint32_t u32;
    uint64_t u64;
    bool boolean;
  } fallback;
} field_t;

#endif /* FIELD_H */
