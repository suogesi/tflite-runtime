#ifndef TYPE_H
#define TYPE_H

#include <stdbool.h>
#include <stddef.h>

typedef enum type {
  I8,
  I32,
  U32,
  U64,
  BOOL,
  ARRAY_I32,
  ARRAY_I64,
  ARRAY_U8,
  ARRAY_BOOL,
  ARRAY_F32,
  TABLE,
  TABLES,
  STRING,
  UNION_BUILTIN_OPTIONS,
  UNION_BUILTIN_OPTIONS2,
  UNION_QUANTIZATION_DETAILS,
} type_t;

size_t size_of(type_t type);
bool is_union(type_t type);

#endif /* TYPE_H */
