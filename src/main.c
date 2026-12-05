#include "array.h"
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

int main(void) {
  void *tensor_buffers[4] = {0};

  table_t schema = parse_i32(model, 0);
  tables_t subgraphs = visit_tables(model, schema, schema_subgraphs);
  if (subgraphs.len != 1) {
    log_fatal("in this demo only simple graph supported!");
    abort();
  }
  table_t subgraph = tables_index(model, subgraphs, 0);

  tables_t tensors = visit_tables(model, subgraph, subgraph_tensors);
  if (tensors.len != 4) {
    log_fatal("in this demo there should be 4 tensors!");
    abort();
  }
  for (size_t i = 0; i < tensors.len; i++) {
    table_t tensor = tables_index(model, tensors, i);
    uint32_t buffer = visit_u32(model, tensor, tensor_buffer);
    log_info("schema.subgraphs[0].tensors[%zu].buffer = %d", i, buffer);

    array_i32_t shape = visit_array_i32(model, tensor, tensor_shape);
    for (size_t j = 0; j < shape.len; j++) {
      log_info("schema.subgraphs[0].tensors[%zu].shape[%zu] = %d", i, j,
               array_i32_index(model, shape, j));
    }
  }

  return 0;
}
