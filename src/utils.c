#include "utils.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int8_t parse_i8(const uint8_t model[], size_t offset) {
  return (int8_t)model[offset];
}

int16_t parse_i16(const uint8_t model[], size_t offset) {
  return (int16_t)parse_u16(model, offset);
}

int32_t parse_i32(const uint8_t model[], size_t offset) {
  return (int32_t)parse_u32(model, offset);
}

int64_t parse_i64(const uint8_t model[], size_t offset) {
  return (int64_t)parse_u64(model, offset);
}

uint8_t parse_u8(const uint8_t model[], size_t offset) { return model[offset]; }

uint16_t parse_u16(const uint8_t model[], size_t offset) {
  uint16_t buffer = 0;
  buffer |= (uint16_t)model[offset];
  buffer |= (uint16_t)model[offset + 1] << 8;
  return buffer;
}

uint32_t parse_u32(const uint8_t model[], size_t offset) {
  uint32_t buffer = 0;
  buffer |= (uint32_t)model[offset];
  buffer |= (uint32_t)model[offset + 1] << 8;
  buffer |= (uint32_t)model[offset + 2] << 16;
  buffer |= (uint32_t)model[offset + 3] << 24;
  return buffer;
}

uint64_t parse_u64(const uint8_t model[], size_t offset) {
  uint64_t buffer = 0;
  buffer |= (uint64_t)model[offset];
  buffer |= (uint64_t)model[offset + 1] << 8;
  buffer |= (uint64_t)model[offset + 2] << 16;
  buffer |= (uint64_t)model[offset + 3] << 24;
  buffer |= (uint64_t)model[offset + 4] << 32;
  buffer |= (uint64_t)model[offset + 5] << 40;
  buffer |= (uint64_t)model[offset + 6] << 48;
  buffer |= (uint64_t)model[offset + 7] << 56;
  return buffer;
}

float parse_f32(const uint8_t model[], size_t offset) {
  return (float)parse_u32(model, offset);
}

bool parse_bool(const uint8_t model[], size_t offset) {
  return model[offset] != 0;
}

char *parse_ascii_string(const uint8_t model[], size_t offset, size_t len) {
  char *str = (char *)malloc(sizeof(char) * (len + 1));
  memcpy(str, &model[offset], len);
  str[len] = '\0';
  return str;
}
