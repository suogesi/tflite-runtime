#ifndef STRUCT_QUANTIZATION_H
#define STRUCT_QUANTIZATION_H

#include "field.h"
#include "type.h"

const field_t quantization_min = {
    .type = ARRAY_F32,
    .offset = 0,
};
const field_t quantization_max = {
    .type = ARRAY_F32,
    .offset = 1,
};
const field_t quantization_scale = {
    .type = ARRAY_F32,
    .offset = 2,
};
const field_t quantization_zero_point = {
    .type = ARRAY_I64,
    .offset = 3,
};
const field_t quantization_details = {
    .type = UNION_QUANTIZATION_DETAILS,
    .offset = 4,
};
const field_t quantization_quantized_dimension = {
    .type = I32,
    .offset = 6,
};

#endif /* STRUCT_QUANTIZATION_H */
