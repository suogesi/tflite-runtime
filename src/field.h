#ifndef FIELD_H
#define FIELD_H

#include "type.h"
#include <stddef.h>

typedef struct field {
  type_t type;
  size_t offset;
} field_t;

#endif /* FIELD_H */
