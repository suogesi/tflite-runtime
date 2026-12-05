#include "interpret.h"
#include "tables.h"
#include "utils.h"
#include <stddef.h>
#include <stdint.h>

int8_t as_i8(const uint8_t model[], size_t offset) {
  return parse_i8(model, offset);
}

int16_t as_i16(const uint8_t model[], size_t offset) {
  return parse_i16(model, offset);
}

int32_t as_i32(const uint8_t model[], size_t offset) {
  return parse_i32(model, offset);
}

int64_t as_i64(const uint8_t model[], size_t offset) {
  return parse_i64(model, offset);
}

uint8_t as_u8(const uint8_t model[], size_t offset) {
  return parse_u8(model, offset);
}

uint16_t as_u16(const uint8_t model[], size_t offset) {
  return parse_u16(model, offset);
}

uint32_t as_u32(const uint8_t model[], size_t offset) {
  return parse_u32(model, offset);
}

uint64_t as_u64(const uint8_t model[], size_t offset) {
  return parse_u64(model, offset);
}

tables_t as_tables(const uint8_t model[], size_t offset) {
  size_t array_offset = parse_i32(model, offset);
  size_t array_location = offset + array_offset;
  size_t len = parse_i32(model, array_location);
  size_t buffer_location = array_location + 4;
  return (tables_t){
      .len = len,
      .location = buffer_location,
  };
}

array_i32_t as_array_i32(const uint8_t model[], size_t offset) {
  size_t array_offset = parse_i32(model, offset);
  size_t array_location = offset + array_offset;
  size_t len = parse_i32(model, array_location);
  size_t buffer_location = array_location + 4;
  return (array_i32_t){
      .len = len,
      .location = buffer_location,
  };
}

array_i64_t as_array_i64(const uint8_t model[], size_t offset) {
  size_t array_offset = parse_i32(model, offset);
  size_t array_location = offset + array_offset;
  size_t len = parse_i32(model, array_location);
  size_t buffer_location = array_location + 4;
  return (array_i64_t){
      .len = len,
      .location = buffer_location,
  };
}

array_u8_t as_array_u8(const uint8_t model[], size_t offset) {
  size_t array_offset = parse_i32(model, offset);
  size_t array_location = offset + array_offset;
  size_t len = parse_i32(model, array_location);
  size_t buffer_location = array_location + 4;
  return (array_u8_t){
      .len = len,
      .location = buffer_location,
  };
}

array_bool_t as_array_bool(const uint8_t model[], size_t offset) {
  size_t array_offset = parse_i32(model, offset);
  size_t array_location = offset + array_offset;
  size_t len = parse_i32(model, array_location);
  size_t buffer_location = array_location + 4;
  return (array_bool_t){
      .len = len,
      .location = buffer_location,
  };
}

array_f32_t as_array_f32(const uint8_t model[], size_t offset) {
  size_t array_offset = parse_i32(model, offset);
  size_t array_location = offset + array_offset;
  size_t len = parse_i32(model, array_location);
  size_t buffer_location = array_location + 4;
  return (array_f32_t){
      .len = len,
      .location = buffer_location,
  };
}
