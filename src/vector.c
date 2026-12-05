#include "vector.h"
#include "log.h"
#include "utils.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static const size_t offset_size = 4;

size_t vector_index(const uint8_t model[], vector_t vector, size_t i) {
  if (i >= vector.len) {
    log_fatal("index out of bound!");
    abort();
  }

  size_t offset_location = vector.location + i * offset_size;
  size_t offset = parse_i32(model, offset_location);
  return offset_location + offset;
}
