#ifndef STRUCT_SUBGRAPH_H
#define STRUCT_SUBGRAPH_H

#include "field.h"
#include "type.h"

const field_t subgraph_tensors = {
    .type = TABLES,
    .offset = 0,
};
const field_t subgraph_inputs = {
    .type = ARRAY_I32,
    .offset = 1,
};
const field_t subgraph_outputs = {
    .type = ARRAY_I32,
    .offset = 2,
};
const field_t subgraph_operators = {
    .type = TABLES,
    .offset = 3,
};
const field_t subgraph_name = {
    .type = STRING,
    .offset = 4,
};
const field_t subgraph_debug_metadata_index = {
    .type = I32,
    .offset = 5,
};

#endif /* STRUCT_SUBGRAPH_H */
