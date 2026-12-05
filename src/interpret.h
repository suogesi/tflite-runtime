#ifndef INTERPRET_H
#define INTERPRET_H

#include "array.h"
#include "tables.h"
#include <stddef.h>
#include <stdint.h>

int8_t as_i8(const uint8_t model[], size_t offset);
int16_t as_i16(const uint8_t model[], size_t offset);
int32_t as_i32(const uint8_t model[], size_t offset);
int64_t as_i64(const uint8_t model[], size_t offset);
uint8_t as_u8(const uint8_t model[], size_t offset);
uint16_t as_u16(const uint8_t model[], size_t offset);
uint32_t as_u32(const uint8_t model[], size_t offset);
uint64_t as_u64(const uint8_t model[], size_t offset);
size_t as_table(const uint8_t model[], size_t offset);
tables_t as_tables(const uint8_t model[], size_t offset);
array_i32_t as_array_i32(const uint8_t model[], size_t offset);
array_i64_t as_array_i64(const uint8_t model[], size_t offset);
array_u8_t as_array_u8(const uint8_t model[], size_t offset);
array_bool_t as_array_bool(const uint8_t model[], size_t offset);
array_f32_t as_array_f32(const uint8_t model[], size_t offset);

#endif /* INTERPRET_H */
