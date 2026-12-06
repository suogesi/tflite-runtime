#include "array.h"
#include "buffer.h"
#include "log.h"
#include "model.h"
#include "schema.h"
#include "subgraph.h"
#include "table.h"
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

static size_t count_tensors(const uint8_t model[], tables_t subgraphs);
static void collect_tensors_metadata(const uint8_t model[], tables_t subgraphs,
                                     tensor_t out[], size_t tensors_count);
static void allocate_tensors(const uint8_t model[], tables_t subgraphs,
                             tables_t buffers, const uint8_t arena[],
                             tensor_t out[], size_t tensors_count);
static size_t tensor_size_in(const uint8_t model[], array_i32_t shape);

int main(void) {
  /* 内存 */
  uint8_t arena[arena_size] = {0};

  /* 计算 tensor 数量 */
  table_t schema = parse_i32(model, 0);
  tables_t subgraphs = visit_tables(model, schema, schema_subgraphs);
  size_t tensors_count = count_tensors(model, subgraphs);

  /* tensor 元信息 */
  tensor_t tensors[tensors_count];
  collect_tensors_metadata(model, subgraphs, tensors, tensors_count);

  /* 为 tensor 分配空间 */
  tables_t buffers = visit_tables(model, schema, schema_buffers);
  allocate_tensors(model, subgraphs, buffers, arena, tensors, tensors_count);

  return 0;
}

static size_t count_tensors(const uint8_t model[], tables_t subgraphs) {
  size_t count = 0;
  for (size_t i = 0; i < subgraphs.len; i++) {
    table_t subgraph = tables_index(model, subgraphs, i);
    tables_t tensors = visit_tables(model, subgraph, subgraph_tensors);
    count += tensors.len;
  }
  return count;
}

static void collect_tensors_metadata(const uint8_t model[], tables_t subgraphs,
                                     tensor_t out[], size_t tensors_count) {
  size_t cur = 0;
  for (size_t i = 0; i < subgraphs.len; i++) {
    table_t subgraph = tables_index(model, subgraphs, i);
    tables_t tensors = visit_tables(model, subgraph, subgraph_tensors);
    for (size_t j = 0; j < tensors.len; j++) {
      if (cur >= tensors_count) {
        log_fatal("index out of bound!");
        abort();
      }
      table_t tensor = tables_index(model, tensors, j);
      uint32_t buffer = visit_u32(model, tensor, tensor_buffer);
      array_i32_t shape = visit_array_i32(model, tensor, tensor_shape);
      out[cur].id = buffer;
      out[cur].shape = shape;
      cur++;
    }
  }
}

static void allocate_tensors(const uint8_t model[], tables_t subgraphs,
                             tables_t buffers, const uint8_t arena[],
                             tensor_t out[], size_t tensors_count) {
  size_t used = 0;
  for (size_t i = 0; i < tensors_count; i++) {
    table_t buffer = tables_index(model, buffers, out[i].id);
    array_u8_t data = visit_array_u8(model, buffer, buffer_data);
    if (data.len != 0) {
      out[i].buffer = &model[data.location];
      continue;
    }
    size_t size = tensor_size_in(model, out[i].shape);
    out[i].buffer = &arena[used];
    used += size;
    if (used > arena_size) {
      log_fatal("out of memory!");
      abort();
    }
  }
}

static size_t tensor_size_in(const uint8_t model[], array_i32_t shape) {
  size_t size = 1;
  for (size_t i = 0; i < shape.len; i++) {
    size *= array_i32_index(model, shape, i);
  }
  return size;
}
