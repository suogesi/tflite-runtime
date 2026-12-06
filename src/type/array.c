#include "type/array.h"
#include "log.h"
#include "utils.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int32_t array_i32_index(const uint8_t model[], array_i32_t array, size_t i) {
  if (i >= array.len) {
    log_fatal("index out of bound!");
    abort();
  }

  size_t location = array.location + i * sizeof(int32_t);
  return parse_i32(model, location);
}

int64_t array_i64_index(const uint8_t model[], array_i64_t array, size_t i) {
  if (i >= array.len) {
    log_fatal("index out of bound!");
    abort();
  }

  size_t location = array.location + i * sizeof(int64_t);
  return parse_i64(model, location);
}

uint8_t array_u8_index(const uint8_t model[], array_u8_t array, size_t i) {
  if (i >= array.len) {
    log_fatal("index out of bound!");
    abort();
  }

  size_t location = array.location + i * sizeof(uint8_t);
  return parse_u8(model, location);
}

bool array_bool_index(const uint8_t model[], array_bool_t array, size_t i) {
  if (i >= array.len) {
    log_fatal("index out of bound!");
    abort();
  }

  size_t location = array.location + i * sizeof(bool);
  return parse_bool(model, location);
}

float array_f32_index(const uint8_t model[], array_f32_t array, size_t i) {
  if (i >= array.len) {
    log_fatal("index out of bound!");
    abort();
  }

  size_t location = array.location + i * sizeof(float);
  return parse_f32(model, location);
}
