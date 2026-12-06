#ifndef STRUCT_TENSOR_H
#define STRUCT_TENSOR_H

#include "field.h"
#include "type.h"

const field_t tensor_shape = {
    .type = ARRAY_I32,
    .offset = 0,
};
const field_t tensor_type = {
    .type = I8,
    .offset = 1,
};
const field_t tensor_buffer = {
    .type = U32,
    .offset = 2,
};
const field_t tensor_name = {
    .type = STRING,
    .offset = 3,
};
const field_t tensor_quantization = {
    .type = TABLE,
    .offset = 4,
};
const field_t tensor_is_variable = {
    .type = BOOL,
    .offset = 5,
};
const field_t tensor_sparsity = {
    .type = TABLE,
    .offset = 6,
};
const field_t tensor_shape_signature = {
    .type = ARRAY_I32,
    .offset = 7,
};
const field_t tensor_has_rank = {
    .type = BOOL,
    .offset = 8,
};
const field_t tensor_variant_tensors = {
    .type = TABLES,
    .offset = 9,
};
const field_t tensor_external_buffer = {
    .type = U32,
    .offset = 10,
};

#endif /* STRUCT_TENSOR_H */
