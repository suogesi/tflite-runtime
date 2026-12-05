#ifndef TABLES_H
#define TABLES_H

#include "table.h"
#include <stddef.h>
#include <stdint.h>

typedef struct tables {
  size_t len;
  size_t location;
} tables_t;

table_t tables_index(const uint8_t model[], tables_t tables, size_t i);

#endif /* TABLES_H */
