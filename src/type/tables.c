#include "type/tables.h"
#include "log.h"
#include "type/table.h"
#include "utils.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static const size_t offset_size = 4;

table_t tables_index(const uint8_t model[], tables_t tables, size_t i) {
  if (i >= tables.len) {
    log_fatal("index out of bound!");
    abort();
  }

  size_t offset_location = tables.location + i * offset_size;
  size_t offset = parse_i32(model, offset_location);
  return offset_location + offset;
}
