#ifndef VISIT_H
#define VISIT_H

#include "field.h"
#include <stddef.h>
#include <stdint.h>

typedef struct union_value {
  uint8_t type;
  size_t location;
} union_value_t;

size_t visit(const uint8_t model[], size_t base, field_t field);
union_value_t visit_union(const uint8_t model[], size_t base, field_t field);

#endif /* VISIT_H */
