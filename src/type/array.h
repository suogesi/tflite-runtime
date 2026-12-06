#ifndef ARRAY_H
#define ARRAY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
  size_t len;
  size_t location;
} array_i32_t;

typedef struct {
  size_t len;
  size_t location;
} array_i64_t;

typedef struct {
  size_t len;
  size_t location;
} array_u8_t;

typedef struct {
  size_t len;
  size_t location;
} array_bool_t;

typedef struct {
  size_t len;
  size_t location;
} array_f32_t;

int32_t array_i32_index(const uint8_t model[], array_i32_t array, size_t i);
int64_t array_i64_index(const uint8_t model[], array_i64_t array, size_t i);
uint8_t array_u8_index(const uint8_t model[], array_u8_t array, size_t i);
bool array_bool_index(const uint8_t model[], array_bool_t array, size_t i);
float array_f32_index(const uint8_t model[], array_f32_t array, size_t i);

#endif /* ARRAY_H */
