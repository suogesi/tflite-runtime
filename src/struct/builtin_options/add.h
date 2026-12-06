#ifndef STRUCT_BUILTIN_OPTIONS_ADD_H
#define STRUCT_BUILTIN_OPTIONS_ADD_H

#include "field.h"
#include "type.h"

const field_t add_fused_activation_function = {
    .type = I8,
    .offset = 0,
};
const field_t add_pot_scale_int16 = {
    .type = BOOL,
    .offset = 1,
};

#endif /* STRUCT_BUILTIN_OPTIONS_ADD_H */
