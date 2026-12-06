#ifndef STRUCT_METADATA_H
#define STRUCT_METADATA_H

#include "field.h"
#include "type.h"

const field_t metadata_name = {
    .type = STRING,
    .offset = 0,
};
const field_t metadata_buffer = {
    .type = U32,
    .offset = 1,
};

#endif /* STRUCT_METADATA_H */
