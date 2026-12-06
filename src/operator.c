#include "operator.h"
#include "log.h"
#include "tensor.h"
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

void fully_connected_operator(const tensor_t *inputs[], size_t inputs_count,
                              tensor_t *outputs[], size_t outputs_count) {
  const tensor_t *input_tensor = inputs[0];
  const tensor_t *weights_tensor = inputs[1];
  const tensor_t *biases_tensor = inputs[2];

  float (*input)[1][2] = input_tensor->buffer;
  float (*weights)[2][2] = weights_tensor->buffer;
  float (*biases)[2] = biases_tensor->buffer;
  float (*output)[1][2] = outputs[0]->buffer;

  for (size_t i = 0; i < 1; i++) {
    for (size_t j = 0; j < 2; j++) {
      float num = 0.0;
      for (size_t k = 0; k < 2; k++) {
        num += (*input)[i][k] * (*weights)[j][k];
      }
      (*output)[i][j] = num + (*biases)[j];
    }
  }
}
