#include "array.h"
#include "interpret.h"
#include "log.h"
#include "model.h"
#include "schema.h"
#include "subgraph.h"
#include "tensor.h"
#include "utils.h"
#include "vector.h"
#include "visit.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
  void *tensor_buffers[4] = {0};

  size_t schema_location = parse_i32(model, 0);

  size_t subgraphs_location = visit(model, schema_location, schema_subgraphs);
  vector_t subgraphs = as_vector(model, subgraphs_location);
  size_t subgraph = vector_index(model, subgraphs, 0);

  size_t tensors_location = visit(model, subgraph, subgraph_tensors);
  vector_t tensors = as_vector(model, tensors_location);
  size_t tensor = vector_index(model, tensors, 0);

  size_t shape_location = visit(model, tensor, tensor_shape);
  array_i32_t shape = as_array_i32(model, shape_location);

  log_info("schema.subgraphs[0].tensors[0].shape[0] = %d",
           array_i32_index(model, shape, 0));
  log_info("schema.subgraphs[0].tensors[0].shape[1] = %d",
           array_i32_index(model, shape, 1));

  return 0;
}
