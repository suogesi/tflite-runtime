#include "type.h"
#include "log.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

size_t size_of(type_t type) {
  if (is_union(type)) {
    return 2;
  } else {
    return 1;
  }
}

bool is_union(type_t type) {
  switch (type) {
  case I8:
  case I32:
  case U32:
  case U64:
  case BOOL:
  case ARRAY_I32:
  case ARRAY_I64:
  case ARRAY_U8:
  case ARRAY_BOOL:
  case ARRAY_F32:
  case TABLE:
  case TABLES:
  case STRING:
    return false;
  case UNION_BUILTIN_OPTIONS:
  case UNION_BUILTIN_OPTIONS2:
  case UNION_QUANTIZATION_DETAILS:
    return true;
  default:
    log_fatal("switch for enum is not exausted!");
    abort();
  }
}
