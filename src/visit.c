#include "visit.h"
#include "field.h"
#include "log.h"
#include "type.h"
#include "utils.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static const size_t null_offset = 0;

static const size_t vtabel_len_size = 2;   /* 虚表长度大小 */
static const size_t vtable_limit_size = 2; /* 虚表偏移上限大小 */
static const size_t offset_size = 2;       /* 虚表偏移大小 */

size_t visit(const uint8_t model[], size_t base, field_t field) {
  if (is_union(field.type)) {
    log_fatal("use visit_union for union type!");
    abort();
  }

  int32_t vtable_reverse_offset = parse_i32(model, base);
  size_t vtable_location = base - vtable_reverse_offset;
  size_t len = parse_i16(model, vtable_location);

  size_t offset_location = vtable_location + vtabel_len_size +
                           vtable_limit_size + field.offset * offset_size;
  if (offset_location >= vtable_location + len) { /* 默认值 */
    return null_offset;
  }

  size_t offset = parse_i16(model, offset_location);
  return base + offset;
}

union_value_t visit_union(const uint8_t model[], size_t base, field_t field) {
  if (!is_union(field.type)) {
    log_fatal("use visit for non-union type!");
    abort();
  }

  int32_t vtable_reverse_offset = parse_i32(model, base);
  size_t vtable_location = base - vtable_reverse_offset;
  size_t len = parse_i16(model, vtable_location);

  size_t type_offset_location = vtable_location + vtabel_len_size +
                                vtable_limit_size + field.offset * offset_size;
  uint8_t type = 0;
  if (type_offset_location < vtable_location + len) {
    size_t type_offset = parse_i16(model, type_offset_location);
    size_t type_location = base + type_offset;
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
      .location = base + value_offset,
  };
}
