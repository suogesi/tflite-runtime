#ifndef STRUCT_SCHEMA_H
#define STRUCT_SCHEMA_H

#include "field.h"
#include "type.h"

const field_t schema_version = {
    .type = U32,
    .offset = 0,
};
const field_t schema_operator_codes = {
    .type = TABLES,
    .offset = 1,
};
const field_t schema_subgraphs = {
    .type = TABLES,
    .offset = 2,
};
const field_t schema_description = {
    .type = STRING,
    .offset = 3,
};
const field_t schema_buffers = {
    .type = TABLES,
    .offset = 4,
};
const field_t schema_metadata_buffer = {
    .type = ARRAY_I32,
    .offset = 5,
};
const field_t schema_metadata = {
    .type = TABLES,
    .offset = 6,
};
const field_t schema_signature_defs = {
    .type = TABLES,
    .offset = 7,
};
const field_t schema_external_buffer_groups = {
    .type = TABLES,
    .offset = 8,
};
const field_t schema_external_buffers = {
    .type = TABLES,
    .offset = 9,
};

#endif /* STRUCT_SCHEMA_H */
