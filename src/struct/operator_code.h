#ifndef OPERATOR_CODE_H
#define OPERATOR_CODE_H

#include "field.h"

const field_t operator_code_deprecated_builtin_code = {
    .type = I8,
    .offset = 0,
};
const field_t operator_code_custom_code = {
    .type = STRING,
    .offset = 1,
};
const field_t operator_code_version = {
    .type = I32,
    .offset = 2,
    .fallback.i32 = 1,
};
const field_t operator_code_builtin_code = {
    .type = I32,
    .offset = 3,
};

#endif /* OPERATOR_CODE_H */
