#include "visit.h"
#include "field.h"
#include "log.h"
#include "type.h"
#include "type/array.h"
#include "type/table.h"
#include "type/tables.h"
#include "utils.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct union_value {
  uint8_t type;
  table_t location;
} union_value_t;

static const size_t null_offset = 0;

static const size_t vtabel_len_size = 2;   /* 虚表长度大小 */
static const size_t vtable_limit_size = 2; /* 虚表偏移上限大小 */
static const size_t offset_size = 2;       /* 虚表偏移大小 */

static size_t visit(const uint8_t model[], table_t table, field_t field);
static union_value_t visit_union(const uint8_t model[], table_t table,
                                 field_t field);

int8_t visit_i8(const uint8_t model[], table_t table, field_t field) {
  if (field.type != I8) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t location = visit(model, table, field);
  if (location == null_offset) {
    return field.fallback.i8;
  }
  return parse_i8(model, location);
}

int32_t visit_i32(const uint8_t model[], table_t table, field_t field) {
  if (field.type != I32) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t location = visit(model, table, field);
  if (location == null_offset) {
    return field.fallback.i32;
  }
  return parse_i32(model, location);
}

uint32_t visit_u32(const uint8_t model[], table_t table, field_t field) {
  if (field.type != U32) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t location = visit(model, table, field);
  if (location == null_offset) {
    return field.fallback.u32;
  }
  return parse_u32(model, location);
}

uint64_t visit_u64(const uint8_t model[], table_t table, field_t field) {
  if (field.type != U64) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t location = visit(model, table, field);
  if (location == null_offset) {
    return field.fallback.u64;
  }
  return parse_u64(model, location);
}

bool visit_bool(const uint8_t model[], table_t table, field_t field) {
  if (field.type != BOOL) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t location = visit(model, table, field);
  if (location == null_offset) {
    return field.fallback.boolean;
  }
  return parse_bool(model, location);
}

array_i32_t visit_array_i32(const uint8_t model[], table_t table,
                            field_t field) {
  if (field.type != ARRAY_I32) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t offset_location = visit(model, table, field);
  if (offset_location == null_offset) {
    return (array_i32_t){
        .len = 0,
        .location = null_offset,
    };
  }
  size_t offset = parse_i32(model, offset_location);
  size_t location = offset_location + offset;
  size_t len = parse_i32(model, location);
  size_t buffer_location = location + 4;
  return (array_i32_t){
      .len = len,
      .location = buffer_location,
  };
}

array_i64_t visit_array_i64(const uint8_t model[], table_t table,
                            field_t field) {
  if (field.type != ARRAY_I64) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t offset_location = visit(model, table, field);
  if (offset_location == null_offset) {
    return (array_i64_t){
        .len = 0,
        .location = null_offset,
    };
  }
  size_t offset = parse_i32(model, offset_location);
  size_t location = offset_location + offset;
  size_t len = parse_i32(model, location);
  size_t buffer_location = location + 4;
  return (array_i64_t){
      .len = len,
      .location = buffer_location,
  };
}

array_u8_t visit_array_u8(const uint8_t model[], table_t table, field_t field) {
  if (field.type != ARRAY_U8) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t offset_location = visit(model, table, field);
  if (offset_location == null_offset) {
    return (array_u8_t){
        .len = 0,
        .location = null_offset,
    };
  }
  size_t offset = parse_i32(model, offset_location);
  size_t location = offset_location + offset;
  size_t len = parse_i32(model, location);
  size_t buffer_location = location + 4;
  return (array_u8_t){
      .len = len,
      .location = buffer_location,
  };
}

array_bool_t visit_array_bool(const uint8_t model[], table_t table,
                              field_t field) {
  if (field.type != ARRAY_BOOL) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t offset_location = visit(model, table, field);
  if (offset_location == null_offset) {
    return (array_bool_t){
        .len = 0,
        .location = null_offset,
    };
  }
  size_t offset = parse_i32(model, offset_location);
  size_t location = offset_location + offset;
  size_t len = parse_i32(model, location);
  size_t buffer_location = location + 4;
  return (array_bool_t){
      .len = len,
      .location = buffer_location,
  };
}

array_f32_t visit_array_f32(const uint8_t model[], table_t table,
                            field_t field) {
  if (field.type != ARRAY_F32) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t offset_location = visit(model, table, field);
  if (offset_location == null_offset) {
    return (array_f32_t){
        .len = 0,
        .location = null_offset,
    };
  }
  size_t offset = parse_i32(model, offset_location);
  size_t location = offset_location + offset;
  size_t len = parse_i32(model, location);
  size_t buffer_location = location + 4;
  return (array_f32_t){
      .len = len,
      .location = buffer_location,
  };
}

table_t visit_table(const uint8_t model[], table_t table, field_t field) {
  if (field.type != TABLE) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t offset_location = visit(model, table, field);
  if (offset_location == null_offset) {
    return null_offset;
  }
  size_t offset = parse_i32(model, offset_location);
  return offset_location + offset;
}

tables_t visit_tables(const uint8_t model[], table_t table, field_t field) {
  if (field.type != TABLES) {
    log_fatal("visit unexpected %d type field!", field.type);
    abort();
  }
  size_t offset_location = visit(model, table, field);
  if (offset_location == null_offset) {
    return (tables_t){
        .len = 0,
        .location = null_offset,
    };
  }
  size_t offset = parse_i32(model, offset_location);
  size_t location = offset_location + offset;
  size_t len = parse_i32(model, location);
  size_t buffer_location = location + 4;
  return (tables_t){
      .len = len,
      .location = buffer_location,
  };
}

static size_t visit(const uint8_t model[], table_t table, field_t field) {
  if (is_union(field.type)) {
    log_fatal("use visit_union for union type!");
    abort();
  }

  int32_t vtable_reverse_offset = parse_i32(model, table);
  size_t vtable_location = table - vtable_reverse_offset;
  size_t len = parse_i16(model, vtable_location);

  size_t offset_location = vtable_location + vtabel_len_size +
                           vtable_limit_size + field.offset * offset_size;
  if (offset_location >= vtable_location + len) { /* 默认值 */
    return null_offset;
  }

  size_t offset = parse_i16(model, offset_location);
  if (offset == 0) {
    return null_offset;
  }
  return table + offset;
}

static union_value_t visit_union(const uint8_t model[], table_t table,
                                 field_t field) {
  if (!is_union(field.type)) {
    log_fatal("use visit for non-union type!");
    abort();
  }

  int32_t vtable_reverse_offset = parse_i32(model, table);
  size_t vtable_location = table - vtable_reverse_offset;
  size_t len = parse_i16(model, vtable_location);

  size_t type_offset_location = vtable_location + vtabel_len_size +
                                vtable_limit_size + field.offset * offset_size;
  uint8_t type = 0;
  if (type_offset_location < vtable_location + len) {
    size_t type_offset = parse_i16(model, type_offset_location);
    size_t type_location = table + type_offset;
    type = parse_u8(model, type_location);
  }

  size_t value_offset_location = type_offset_location + offset_size;
  if (value_offset_location < vtable_location + len) { /* 默认值 */
    return (union_value_t){
        .type = type,
        .location = null_offset,
    };
  }

  size_t value_offset = parse_i16(model, value_offset_location);
  return (union_value_t){
      .type = type,
      .location = table + value_offset,
  };
}
