#include "operator.h"
#include "log.h"
#include "tensor.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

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
  return;
}
