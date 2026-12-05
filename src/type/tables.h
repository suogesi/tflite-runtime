#ifndef TABLES_H
#define TABLES_H

#include <stddef.h>
#include <stdint.h>

typedef struct tables {
  size_t len;
  size_t location;
} tables_t;

size_t tables_index(const uint8_t model[], tables_t vector, size_t i);

#endif /* TABLES_H */
