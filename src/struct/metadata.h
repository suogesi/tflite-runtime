#ifndef METADATA_H
#define METADATA_H

#include "field.h"

const field_t metadata_name = {
    .type = STRING,
    .offset = 0,
};
const field_t metadata_buffer = {
    .type = U32,
    .offset = 1,
};

#endif /* METADATA_H */
