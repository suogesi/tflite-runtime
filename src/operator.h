#ifndef OPERATOR_H
#define OPERATOR_H

#include "tensor.h"
#include "visit.h"
#include <stddef.h>
#include <stdint.h>

typedef void (*operator_t)(const uint8_t model[], union_t, const tensor_t *[],
                           size_t, tensor_t *[], size_t);

operator_t find_operator(int32_t builtin_code);
void add_operator(const uint8_t model[], union_t builtin_options,
                  const tensor_t *inputs[], size_t inputs_count,
                  tensor_t *outputs[], size_t outputs_count);
void conv_2d_operator(const uint8_t model[], union_t builtin_options,
                      const tensor_t *inputs[], size_t inputs_count,
                      tensor_t *outputs[], size_t outputs_count);
void depthwise_conv_2d_operator(const uint8_t model[], union_t builtin_options,
                                const tensor_t *inputs[], size_t inputs_count,
                                tensor_t *outputs[], size_t outputs_count);
void fully_connected_operator(const uint8_t model[], union_t builtin_options,
                              const tensor_t *inputs[], size_t inputs_count,
                              tensor_t *outputs[], size_t outputs_count);
void pad_operator(const uint8_t model[], union_t builtin_options,
                  const tensor_t *inputs[], size_t inputs_count,
                  tensor_t *outputs[], size_t outputs_count);
void mean_operator(const uint8_t model[], union_t builtin_options,
                   const tensor_t *inputs[], size_t inputs_count,
                   tensor_t *outputs[], size_t outputs_count);

#endif /* OPERATOR_H */
