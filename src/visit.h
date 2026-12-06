#ifndef VISIT_H
#define VISIT_H

#include "field.h"
#include "type/array.h"
#include "type/tables.h"
#include <stddef.h>
#include <stdint.h>

typedef struct {
  uint8_t type;
  table_t table;
} union_t;

int8_t visit_i8(const uint8_t model[], table_t table, field_t field);
int32_t visit_i32(const uint8_t model[], table_t table, field_t field);
uint32_t visit_u32(const uint8_t model[], table_t table, field_t field);
uint64_t visit_u64(const uint8_t model[], table_t table, field_t field);
bool visit_bool(const uint8_t model[], table_t table, field_t field);
array_i32_t visit_array_i32(const uint8_t model[], table_t table,
                            field_t field);
array_i64_t visit_array_i64(const uint8_t model[], table_t table,
                            field_t field);
array_u8_t visit_array_u8(const uint8_t model[], table_t table, field_t field);
array_bool_t visit_array_bool(const uint8_t model[], table_t table,
                              field_t field);
array_f32_t visit_array_f32(const uint8_t model[], table_t table,
                            field_t field);
table_t visit_table(const uint8_t model[], table_t table, field_t field);
tables_t visit_tables(const uint8_t model[], table_t table, field_t field);
union_t visit_union(const uint8_t model[], table_t table, field_t field);

#endif /* VISIT_H */
