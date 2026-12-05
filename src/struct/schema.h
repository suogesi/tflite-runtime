#ifndef SCHEMA_H
#define SCHEMA_H

#include "field.h"

const field_t version = {
    .type = U32,
    .offset = 0,
};
const field_t operator_codes = {
    .type = TABLES,
    .offset = 1,
};
const field_t subgraphs = {
    .type = TABLES,
    .offset = 2,
};
const field_t description = {
    .type = STRING,
    .offset = 3,
};
const field_t buffers = {
    .type = TABLES,
    .offset = 4,
};
const field_t metadata_buffer = {
    .type = ARRAY_I32,
    .offset = 5,
};
const field_t metadata = {
    .type = TABLES,
    .offset = 6,
};
const field_t signature_defs = {
    .type = TABLES,
    .offset = 7,
};
const field_t external_buffer_groups = {
    .type = TABLES,
    .offset = 8,
};
const field_t external_buffers = {
    .type = TABLES,
    .offset = 9,
};

#endif /* SCHEMA_H */
