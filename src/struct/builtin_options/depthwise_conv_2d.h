#ifndef STRUCT_BUILTIN_OPTIONS_DEPTHWISE_CONV_2D_H
#define STRUCT_BUILTIN_OPTIONS_DEPTHWISE_CONV_2D_H

#include "field.h"
#include "type.h"

const field_t depthwise_conv_2d_padding = {
    .type = I8,
    .offset = 0,
};
const field_t depthwise_conv_2d_stride_w = {
    .type = I32,
    .offset = 1,
};
const field_t depthwise_conv_2d_stride_h = {
    .type = I32,
    .offset = 2,
};
const field_t depthwise_conv_2d_depth_multiplier = {
    .type = I32,
    .offset = 3,
};
const field_t depthwise_conv_2d_fused_activation_function = {
    .type = I8,
    .offset = 4,
};
const field_t depthwise_conv_2d_dilation_w_factor = {
    .type = I32,
    .offset = 5,
};
const field_t depthwise_conv_2d_dilation_h_factor = {
    .type = I32,
    .offset = 6,
};

#endif /* STRUCT_BUILTIN_OPTIONS_DEPTHWISE_CONV_2D_H */
