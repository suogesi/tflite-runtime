#ifndef STRUCT_OPERATOR_H
#define STRUCT_OPERATOR_H

#include "field.h"
#include "type.h"

const field_t operator_opcode_index = {
    .type = U32,
    .offset = 0,
};
const field_t operator_inputs = {
    .type = ARRAY_I32,
    .offset = 1,
};
const field_t operator_outputs = {
    .type = ARRAY_I32,
    .offset = 2,
};
const field_t operator_builtin_options = {
    .type = UNION_BUILTIN_OPTIONS,
    .offset = 3,
};
const field_t operator_custom_options = {
    .type = ARRAY_U8,
    .offset = 5,
};
const field_t operator_custom_options_format = {
    .type = I8,
    .offset = 6,
};
const field_t operator_mutating_variable_inputs = {
    .type = ARRAY_BOOL,
    .offset = 7,
};
const field_t operator_intermediates = {
    .type = ARRAY_I32,
    .offset = 8,
};
const field_t operator_large_custom_options_offset = {
    .type = U64,
    .offset = 9,
};
const field_t operator_large_custom_options_size = {
    .type = U64,
    .offset = 10,
};
const field_t operator_builtin_options_2 = {
    .type = UNION_BUILTIN_OPTIONS2,
    .offset = 11,
};
const field_t operator_debug_metadata_index = {
    .type = I32,
    .offset = 13,
    .fallback.i32 = -1,
};

#endif /* STRUCT_OPERATOR_H */
