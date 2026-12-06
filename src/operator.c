#include "operator.h"
#include "log.h"
#include "tensor.h"
#include "type/array.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

operator_t find_operator(int32_t builtin_code) {
  switch (builtin_code) {
  case 9:
    return fully_connected_operator;
  default:
    log_fatal("operator not implemented yet!");
    abort();
  }
}

void fully_connected_operator(const uint8_t model[], const tensor_t *inputs[],
                              size_t inputs_count, tensor_t *outputs[],
                              size_t outputs_count) {
  const tensor_t *input_tensor = inputs[0];
  const tensor_t *weights_tensor = inputs[1];
  const tensor_t *biases_tensor = inputs[2];

  size_t n = array_i32_index(model, input_tensor->shape, 0);
  size_t input_dimension = array_i32_index(model, input_tensor->shape, 1);
  size_t output_dimension = array_i32_index(model, outputs[0]->shape, 1);

  float (*input)[n][input_dimension] = input_tensor->buffer;
  float (*weights)[input_dimension][output_dimension] = weights_tensor->buffer;
  float (*biases)[output_dimension] = biases_tensor->buffer;
  float (*output)[n][input_dimension] = outputs[0]->buffer;

  for (size_t i = 0; i < n; i++) {
    for (size_t j = 0; j < output_dimension; j++) {
      float num = 0.0;
      for (size_t k = 0; k < input_dimension; k++) {
        num += (*input)[i][k] * (*weights)[j][k];
      }
      (*output)[i][j] = num + (*biases)[j];
    }
  }
}
