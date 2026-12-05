
#include "array.h"
#include "log.h"
#include "utils.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static const size_t i32_size = 4;

int32_t array_i32_index(const uint8_t model[], array_i32_t array, size_t i) {
  if (i >= array.len) {
    log_fatal("index out of bound!");
    abort();
  }

  size_t location = array.location + i * i32_size;
  return parse_i32(model, location);
}
