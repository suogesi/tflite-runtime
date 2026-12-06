#include "array.h"
#include "buffer.h"
#include "log.h"
#include "model.h"
#include "schema.h"
#include "subgraph.h"
#include "tables.h"
#include "tensor.h"
#include "utils.h"
#include "visit.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define arena_size 1024

typedef struct {
  size_t id;
  array_i32_t shape;
  const void *buffer;
} tensor_t;

static size_t tensor_size_in(array_i32_t shape);

int main(void) {
  table_t schema = parse_i32(model, 0);
  tables_t subgraphs = visit_tables(model, schema, schema_subgraphs);
  table_t subgraph = tables_index(model, subgraphs, 0);

  /* 找出所有被 tensor 使用的 buffer 作为 ID */
  tables_t tensors = visit_tables(model, subgraph, subgraph_tensors);
  size_t tensors_count = tensors.len;
  tensor_t tensors_record[tensors_count];
  for (size_t i = 0; i < tensors_count; i++) {
    tensor_t *cur_tensor = &tensors_record[i];

    table_t tensor = tables_index(model, tensors, i);
    uint32_t buffer = visit_u32(model, tensor, tensor_buffer);
    array_i32_t shape = visit_array_i32(model, tensor, tensor_shape);

    cur_tensor->id = buffer;
    cur_tensor->shape = shape;
  }

  /* 为 tensor 分配空间 */
  uint8_t arena[arena_size] = {0};
  size_t used = 0;
  tables_t buffers = visit_tables(model, schema, schema_buffers);
  for (size_t i = 0; i < tensors_count; i++) {
    tensor_t *cur_tensor = &tensors_record[i];

    table_t buffer = tables_index(model, buffers, cur_tensor->id);
    array_u8_t data = visit_array_u8(model, buffer, buffer_data);
    if (data.len != 0) {
      cur_tensor->buffer = &model[data.location];
      continue;
    }
    size_t size = tensor_size_in(cur_tensor->shape);
    cur_tensor->buffer = &arena[used];
    used += size;
    if (used > arena_size) {
      log_fatal("out of memory!");
      abort();
    }
  }

  return 0;
}

static size_t tensor_size_in(array_i32_t shape) {
  size_t size = 1;
  for (size_t i = 0; i < shape.len; i++) {
    size *= array_i32_index(model, shape, i);
  }
  return size;
}
