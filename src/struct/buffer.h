#ifndef BUFFER_H
#define BUFFER_H

#include "field.h"

const field_t buffer_data = {
    .type = ARRAY_U8,
    .offset = 0,
};
const field_t buffer_offset = {
    .type = U64,
    .offset = 1,
};
const field_t buffer_size = {
    .type = U64,
    .offset = 2,
};

#endif /* BUFFER_H */
