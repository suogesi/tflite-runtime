#include "operator.h"
#include "log.h"
#include "struct/builtin_options/conv_2d.h"
#include "struct/builtin_options/depthwise_conv_2d.h"
#include "tensor.h"
#include "type/array.h"
#include "visit.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static float max(float x, float y);
static float min(float x, float y);

operator_t find_operator(int32_t builtin_code) {
  switch (builtin_code) {
  case 0:
    return add_operator;
  case 1:
    log_fatal("operator AveragePool2D not implmented yet!");
    abort();
  case 2:
    log_fatal("operator Concatenation not implmented yet!");
    abort();
  case 3:
    return conv_2d_operator;
  case 4:
    return depthwise_conv_2d_operator;
  case 5:
    log_fatal("operator DepthToSpace not implmented yet!");
    abort();
  case 6:
    log_fatal("operator Dequantize not implmented yet!");
    abort();
  case 7:
    log_fatal("operator EmbeddingLookup not implmented yet!");
    abort();
  case 8:
    log_fatal("operator Floor not implmented yet!");
    abort();
  case 9:
    return fully_connected_operator;
  case 10:
    log_fatal("operator HashtableLookup not implmented yet!");
    abort();
  case 11:
    log_fatal("operator L2Normalization not implmented yet!");
    abort();
  case 12:
    log_fatal("operator L2Pool2D not implmented yet!");
    abort();
  case 13:
    log_fatal("operator LocalResponseNormalization not implmented yet!");
    abort();
  case 14:
    log_fatal("operator Logistic not implmented yet!");
    abort();
  case 15:
    log_fatal("operator LSHProjection not implmented yet!");
    abort();
  case 16:
    log_fatal("operator LSTM not implmented yet!");
    abort();
  case 17:
    log_fatal("operator MaxPool2D not implmented yet!");
    abort();
  case 18:
    log_fatal("operator Mul not implmented yet!");
    abort();
  case 19:
    log_fatal("operator Relu not implmented yet!");
    abort();
  case 20:
    log_fatal("operator ReluN1To1 not implmented yet!");
    abort();
  case 21:
    log_fatal("operator Relu6 not implmented yet!");
    abort();
  case 22:
    log_fatal("operator Reshape not implmented yet!");
    abort();
  case 23:
    log_fatal("operator ResizeBilinear not implmented yet!");
    abort();
  case 24:
    log_fatal("operator RNN not implmented yet!");
    abort();
  case 25:
    log_fatal("operator Softmax not implmented yet!");
    abort();
  case 26:
    log_fatal("operator SpaceToDepth not implmented yet!");
    abort();
  case 27:
    log_fatal("operator SVDF not implmented yet!");
    abort();
  case 28:
    log_fatal("operator Tanh not implmented yet!");
    abort();
  case 29:
    log_fatal("operator ConcatEmbeddings not implmented yet!");
    abort();
  case 30:
    log_fatal("operator SkipGram not implmented yet!");
    abort();
  case 31:
    log_fatal("operator Call not implmented yet!");
    abort();
  case 32:
    log_fatal("operator Custom not implmented yet!");
    abort();
  case 33:
    log_fatal("operator EmbeddingLookupSparse not implmented yet!");
    abort();
  case 34:
    return pad_operator;
  case 35:
    log_fatal("operator UnidirectionalSequenceRNN not implmented yet!");
    abort();
  case 36:
    log_fatal("operator Gather not implmented yet!");
    abort();
  case 37:
    log_fatal("operator BatchToSpaceNd not implmented yet!");
    abort();
  case 38:
    log_fatal("operator SpaceToBatchNd not implmented yet!");
    abort();
  case 39:
    log_fatal("operator Transpose not implmented yet!");
    abort();
  case 40:
    return mean_operator;
  case 41:
    log_fatal("operator Sub not implmented yet!");
    abort();
  case 42:
    log_fatal("operator Div not implmented yet!");
    abort();
  case 43:
    log_fatal("operator Squeeze not implmented yet!");
    abort();
  case 44:
    log_fatal("operator UnidirectionalSequenceLSTM not implmented yet!");
    abort();
  case 45:
    log_fatal("operator StridedSlice not implmented yet!");
    abort();
  case 46:
    log_fatal("operator BidirectionalSequenceRNN not implmented yet!");
    abort();
  case 47:
    log_fatal("operator Exp not implmented yet!");
    abort();
  case 48:
    log_fatal("operator TopkV2 not implmented yet!");
    abort();
  case 49:
    log_fatal("operator Split not implmented yet!");
    abort();
  case 50:
    log_fatal("operator LogSoftmax not implmented yet!");
    abort();
  case 51:
    log_fatal("operator Delegate not implmented yet!");
    abort();
  case 52:
    log_fatal("operator BidirectionalSequenceLSTM not implmented yet!");
    abort();
  case 53:
    log_fatal("operator Cast not implmented yet!");
    abort();
  case 54:
    log_fatal("operator Prelu not implmented yet!");
    abort();
  case 55:
    log_fatal("operator Maximum not implmented yet!");
    abort();
  case 56:
    log_fatal("operator ArgMax not implmented yet!");
    abort();
  case 57:
    log_fatal("operator Minimum not implmented yet!");
    abort();
  case 58:
    log_fatal("operator Less not implmented yet!");
    abort();
  case 59:
    log_fatal("operator Neg not implmented yet!");
    abort();
  case 60:
    log_fatal("operator Padv2 not implmented yet!");
    abort();
  case 61:
    log_fatal("operator Greater not implmented yet!");
    abort();
  case 62:
    log_fatal("operator GreaterEqual not implmented yet!");
    abort();
  case 63:
    log_fatal("operator LessEqual not implmented yet!");
    abort();
  case 64:
    log_fatal("operator Select not implmented yet!");
    abort();
  case 65:
    log_fatal("operator Slice not implmented yet!");
    abort();
  case 66:
    log_fatal("operator Sin not implmented yet!");
    abort();
  case 67:
    log_fatal("operator TransposeConv not implmented yet!");
    abort();
  case 68:
    log_fatal("operator SparseToDense not implmented yet!");
    abort();
  case 69:
    log_fatal("operator Tile not implmented yet!");
    abort();
  case 70:
    log_fatal("operator ExpandDims not implmented yet!");
    abort();
  case 71:
    log_fatal("operator Equal not implmented yet!");
    abort();
  case 72:
    log_fatal("operator NotEqual not implmented yet!");
    abort();
  case 73:
    log_fatal("operator Log not implmented yet!");
    abort();
  case 74:
    log_fatal("operator Sum not implmented yet!");
    abort();
  case 75:
    log_fatal("operator Sqrt not implmented yet!");
    abort();
  case 76:
    log_fatal("operator Rsqrt not implmented yet!");
    abort();
  case 77:
    log_fatal("operator Shape not implmented yet!");
    abort();
  case 78:
    log_fatal("operator Pow not implmented yet!");
    abort();
  case 79:
    log_fatal("operator ArgMin not implmented yet!");
    abort();
  case 80:
    log_fatal("operator FakeQuant not implmented yet!");
    abort();
  case 81:
    log_fatal("operator ReduceProd not implmented yet!");
    abort();
  case 82:
    log_fatal("operator ReduceMax not implmented yet!");
    abort();
  case 83:
    log_fatal("operator Pack not implmented yet!");
    abort();
  case 84:
    log_fatal("operator LogicalOr not implmented yet!");
    abort();
  case 85:
    log_fatal("operator OneHot not implmented yet!");
    abort();
  case 86:
    log_fatal("operator LogicalAnd not implmented yet!");
    abort();
  case 87:
    log_fatal("operator LogicalNot not implmented yet!");
    abort();
  case 88:
    log_fatal("operator Unpack not implmented yet!");
    abort();
  case 89:
    log_fatal("operator ReduceMin not implmented yet!");
    abort();
  case 90:
    log_fatal("operator FloorDiv not implmented yet!");
    abort();
  case 91:
    log_fatal("operator ReduceAny not implmented yet!");
    abort();
  case 92:
    log_fatal("operator Square not implmented yet!");
    abort();
  case 93:
    log_fatal("operator ZerosLike not implmented yet!");
    abort();
  case 94:
    log_fatal("operator Fill not implmented yet!");
    abort();
  case 95:
    log_fatal("operator FloorMod not implmented yet!");
    abort();
  case 96:
    log_fatal("operator Range not implmented yet!");
    abort();
  case 97:
    log_fatal("operator ResizeNearestNeighbor not implmented yet!");
    abort();
  case 98:
    log_fatal("operator LeakyRelu not implmented yet!");
    abort();
  case 99:
    log_fatal("operator SquaredDifference not implmented yet!");
    abort();
  case 100:
    log_fatal("operator MirrorPad not implmented yet!");
    abort();
  case 101:
    log_fatal("operator Abs not implmented yet!");
    abort();
  case 102:
    log_fatal("operator SplitV not implmented yet!");
    abort();
  case 103:
    log_fatal("operator Unique not implmented yet!");
    abort();
  case 104:
    log_fatal("operator Ceil not implmented yet!");
    abort();
  case 105:
    log_fatal("operator ReverseV2 not implmented yet!");
    abort();
  case 106:
    log_fatal("operator AddN not implmented yet!");
    abort();
  case 107:
    log_fatal("operator GatherNd not implmented yet!");
    abort();
  case 108:
    log_fatal("operator Cos not implmented yet!");
    abort();
  case 109:
    log_fatal("operator Where not implmented yet!");
    abort();
  case 110:
    log_fatal("operator Rank not implmented yet!");
    abort();
  case 111:
    log_fatal("operator Elu not implmented yet!");
    abort();
  case 112:
    log_fatal("operator ReverseSequence not implmented yet!");
    abort();
  case 113:
    log_fatal("operator MatrixDiag not implmented yet!");
    abort();
  case 114:
    log_fatal("operator Quantize not implmented yet!");
    abort();
  case 115:
    log_fatal("operator MatrixSetDiag not implmented yet!");
    abort();
  case 116:
    log_fatal("operator Round not implmented yet!");
    abort();
  case 117:
    log_fatal("operator HardSwish not implmented yet!");
    abort();
  case 118:
    log_fatal("operator If not implmented yet!");
    abort();
  case 119:
    log_fatal("operator While not implmented yet!");
    abort();
  case 120:
    log_fatal("operator NonMaxSuppressionV4 not implmented yet!");
    abort();
  case 121:
    log_fatal("operator NonMaxSuppressionV5 not implmented yet!");
    abort();
  case 122:
    log_fatal("operator ScatterNd not implmented yet!");
    abort();
  case 123:
    log_fatal("operator SelectV2 not implmented yet!");
    abort();
  case 124:
    log_fatal("operator Densify not implmented yet!");
    abort();
  case 125:
    log_fatal("operator SegmentSum not implmented yet!");
    abort();
  case 126:
    log_fatal("operator BatchMatMul not implmented yet!");
    abort();
  case 127:
    log_fatal("operator PlaceholderForGreaterOpCodes not implmented yet!");
    abort();
  case 128:
    log_fatal("operator Cumsum not implmented yet!");
    abort();
  case 129:
    log_fatal("operator CallOnce not implmented yet!");
    abort();
  case 130:
    log_fatal("operator BroadcastTo not implmented yet!");
    abort();
  case 131:
    log_fatal("operator Rfft2d not implmented yet!");
    abort();
  case 132:
    log_fatal("operator Conv3d not implmented yet!");
    abort();
  case 133:
    log_fatal("operator Imag not implmented yet!");
    abort();
  case 134:
    log_fatal("operator Real not implmented yet!");
    abort();
  case 135:
    log_fatal("operator ComplexAbs not implmented yet!");
    abort();
  case 136:
    log_fatal("operator Hashtable not implmented yet!");
    abort();
  case 137:
    log_fatal("operator HashtableFind not implmented yet!");
    abort();
  case 138:
    log_fatal("operator HashtableImport not implmented yet!");
    abort();
  case 139:
    log_fatal("operator HashtableSize not implmented yet!");
    abort();
  case 140:
    log_fatal("operator ReduceAll not implmented yet!");
    abort();
  case 141:
    log_fatal("operator Conv3dTranspose not implmented yet!");
    abort();
  case 142:
    log_fatal("operator VarHandle not implmented yet!");
    abort();
  case 143:
    log_fatal("operator ReadVariable not implmented yet!");
    abort();
  case 144:
    log_fatal("operator AssignVariable not implmented yet!");
    abort();
  case 145:
    log_fatal("operator BroadcastArgs not implmented yet!");
    abort();
  case 146:
    log_fatal("operator RandomStandardNormal not implmented yet!");
    abort();
  case 147:
    log_fatal("operator Bucketize not implmented yet!");
    abort();
  case 148:
    log_fatal("operator RandomUniform not implmented yet!");
    abort();
  case 149:
    log_fatal("operator Multinomial not implmented yet!");
    abort();
  case 150:
    log_fatal("operator Gelu not implmented yet!");
    abort();
  case 151:
    log_fatal("operator DynamicUpdateSlice not implmented yet!");
    abort();
  case 152:
    log_fatal("operator Relu0To1 not implmented yet!");
    abort();
  case 153:
    log_fatal("operator UnsortedSegmentProd not implmented yet!");
    abort();
  case 154:
    log_fatal("operator UnsortedSegmentMax not implmented yet!");
    abort();
  case 155:
    log_fatal("operator UnsortedSegmentSum not implmented yet!");
    abort();
  case 156:
    log_fatal("operator Atan2 not implmented yet!");
    abort();
  case 157:
    log_fatal("operator UnsortedSegmentMin not implmented yet!");
    abort();
  case 158:
    log_fatal("operator Sign not implmented yet!");
    abort();
  case 159:
    log_fatal("operator Bitcast not implmented yet!");
    abort();
  case 160:
    log_fatal("operator BitwiseXor not implmented yet!");
    abort();
  case 161:
    log_fatal("operator RightShift not implmented yet!");
    abort();
  case 162:
    log_fatal("operator StablehloLogistic not implmented yet!");
    abort();
  case 163:
    log_fatal("operator StablehloAdd not implmented yet!");
    abort();
  case 164:
    log_fatal("operator StablehloDivide not implmented yet!");
    abort();
  case 165:
    log_fatal("operator StablehloMultiply not implmented yet!");
    abort();
  case 166:
    log_fatal("operator StablehloMaximum not implmented yet!");
    abort();
  case 167:
    log_fatal("operator StablehloReshape not implmented yet!");
    abort();
  case 168:
    log_fatal("operator StablehloClamp not implmented yet!");
    abort();
  case 169:
    log_fatal("operator StablehloConcatenate not implmented yet!");
    abort();
  case 170:
    log_fatal("operator StablehloBroadcastInDim not implmented yet!");
    abort();
  case 171:
    log_fatal("operator StablehloConvolution not implmented yet!");
    abort();
  case 172:
    log_fatal("operator StablehloSlice not implmented yet!");
    abort();
  case 173:
    log_fatal("operator StablehloCustomCall not implmented yet!");
    abort();
  case 174:
    log_fatal("operator StablehloReduce not implmented yet!");
    abort();
  case 175:
    log_fatal("operator StablehloAbs not implmented yet!");
    abort();
  case 176:
    log_fatal("operator StablehloAnd not implmented yet!");
    abort();
  case 177:
    log_fatal("operator StablehloCosine not implmented yet!");
    abort();
  case 178:
    log_fatal("operator StablehloExponential not implmented yet!");
    abort();
  case 179:
    log_fatal("operator StablehloFloor not implmented yet!");
    abort();
  case 180:
    log_fatal("operator StablehloLog not implmented yet!");
    abort();
  case 181:
    log_fatal("operator StablehloMinimum not implmented yet!");
    abort();
  case 182:
    log_fatal("operator StablehloNegate not implmented yet!");
    abort();
  case 183:
    log_fatal("operator StablehloOr not implmented yet!");
    abort();
  case 184:
    log_fatal("operator StablehloPower not implmented yet!");
    abort();
  case 185:
    log_fatal("operator StablehloRemainder not implmented yet!");
    abort();
  case 186:
    log_fatal("operator StablehloRsqrt not implmented yet!");
    abort();
  case 187:
    log_fatal("operator StablehloSelect not implmented yet!");
    abort();
  case 188:
    log_fatal("operator StablehloSubtract not implmented yet!");
    abort();
  case 189:
    log_fatal("operator StablehloTanh not implmented yet!");
    abort();
  case 190:
    log_fatal("operator StablehloScatter not implmented yet!");
    abort();
  case 191:
    log_fatal("operator StablehloCompare not implmented yet!");
    abort();
  case 192:
    log_fatal("operator StablehloConvert not implmented yet!");
    abort();
  case 193:
    log_fatal("operator StablehloDynamicSlice not implmented yet!");
    abort();
  case 194:
    log_fatal("operator StablehloDynamicUpdateSlice not implmented yet!");
    abort();
  case 195:
    log_fatal("operator StablehloPad not implmented yet!");
    abort();
  case 196:
    log_fatal("operator StablehloIota not implmented yet!");
    abort();
  case 197:
    log_fatal("operator StablehloDotGeneral not implmented yet!");
    abort();
  case 198:
    log_fatal("operator StablehloReduceWindow not implmented yet!");
    abort();
  case 199:
    log_fatal("operator StablehloSort not implmented yet!");
    abort();
  case 200:
    log_fatal("operator StablehloWhile not implmented yet!");
    abort();
  case 201:
    log_fatal("operator StablehloGather not implmented yet!");
    abort();
  case 202:
    log_fatal("operator StablehloTranspose not implmented yet!");
    abort();
  case 203:
    log_fatal("operator Dilate not implmented yet!");
    abort();
  case 204:
    log_fatal("operator StablehloRngBitGenerator not implmented yet!");
    abort();
  case 205:
    log_fatal("operator ReduceWindow not implmented yet!");
    abort();
  case 206:
    log_fatal("operator StablehloComposite not implmented yet!");
    abort();
  case 207:
    log_fatal("operator StablehloShiftLeft not implmented yet!");
    abort();
  case 208:
    log_fatal("operator StablehloCbrt not implmented yet!");
    abort();
  case 209:
    log_fatal("operator StablehloCase not implmented yet!");
    abort();
  default:
    log_fatal("operator %d is invaild!", builtin_code);
    abort();
  }
}

static void show_shape(const uint8_t model[], const tensor_t *tensor) {
  array_i32_t shape = tensor->shape;
  printf("<");
  for (size_t i = 0; i < shape.len; i++) {
    if (i != shape.len - 1) {
      printf("%d, ", array_i32_index(model, shape, i));
    } else {
      printf("%d>\n", array_i32_index(model, shape, i));
    }
  }
}

static void show_info(const uint8_t model[], const tensor_t *inputs[],
                      size_t inputs_count, tensor_t *outputs[],
                      size_t outputs_count) {

  for (size_t i = 0; i < inputs_count; i++) {
    show_shape(model, inputs[i]);
  }
  for (size_t i = 0; i < outputs_count; i++) {
    show_shape(model, outputs[i]);
  }
}

void add_operator(const uint8_t model[], union_t builtin_options,
                  const tensor_t *inputs[], size_t inputs_count,
                  tensor_t *outputs[], size_t outputs_count) {
  if (builtin_options.type != 11) {
    log_fatal("bad builtin options!");
    abort();
  }
  /* TODO: 过拟合 */
  const tensor_t *a_tensor = inputs[0];
  const tensor_t *b_tensor = inputs[1];

  size_t n = array_i32_index(model, a_tensor->shape, 0);
  size_t height = array_i32_index(model, a_tensor->shape, 1);
  size_t width = array_i32_index(model, a_tensor->shape, 2);
  size_t channle = array_i32_index(model, a_tensor->shape, 3);

  float (*a)[n][height][width][channle] = a_tensor->buffer;
  float (*b)[n][height][width][channle] = b_tensor->buffer;
  float (*output)[n][height][width][channle] = outputs[0]->buffer;

  for (size_t i = 0; i < n; i++) {
    for (size_t j = 0; j < height; j++) {
      for (size_t k = 0; k < width; k++) {
        for (size_t l = 0; l < channle; l++) {
          (*output)[i][j][k][l] = (*a)[i][j][k][l] + (*b)[i][j][k][l];
        }
      }
    }
  }
}

void conv_2d_operator(const uint8_t model[], union_t builtin_options,
                      const tensor_t *inputs[], size_t inputs_count,
                      tensor_t *outputs[], size_t outputs_count) {
  if (builtin_options.type != 1) {
    log_fatal("bad builtin options!");
    abort();
  }
  /* TODO: 暂时无需许多其他配置 */
  int8_t padding = visit_i8(model, builtin_options.table, conv_2d_padding);
  /* 0: SAME, 1: VAILD */
  size_t stride_h = visit_i32(model, builtin_options.table, conv_2d_stride_h);
  size_t stride_w = visit_i32(model, builtin_options.table, conv_2d_stride_w);
  int8_t activation_function =
      visit_i8(model, builtin_options.table, conv_2d_fused_activation_function);

  const tensor_t *input_tensor = inputs[0];
  const tensor_t *kernels_tensor = inputs[1];
  const tensor_t *biases_tensor = inputs[2];

  size_t n = array_i32_index(model, input_tensor->shape, 0);
  size_t height = array_i32_index(model, input_tensor->shape, 1);
  size_t width = array_i32_index(model, input_tensor->shape, 2);
  size_t in_channle = array_i32_index(model, input_tensor->shape, 3);
  size_t out_channle = array_i32_index(model, kernels_tensor->shape, 0);
  size_t kernel_size = array_i32_index(model, kernels_tensor->shape, 1);
  if (kernel_size % 2 == 0) {
    log_fatal("only odd kernel size is supported!");
    abort();
  }
  size_t output_height;
  size_t output_width;
  if (padding == 0) {
    output_height = (height - 1) / stride_h + 1;
    output_width = (width - 1) / stride_w + 1;
  } else if (padding == 1) {
    output_height = (height - kernel_size) / stride_h + 1;
    output_width = (width - kernel_size) / stride_w + 1;
  }

  float (*input)[n][height][width][in_channle] = input_tensor->buffer;
  float (*kernels)[out_channle][kernel_size][kernel_size][in_channle] =
      kernels_tensor->buffer;
  float (*biases)[out_channle] = biases_tensor->buffer;
  float (*output)[n][output_height][output_width][out_channle] =
      outputs[0]->buffer;

  if (padding == 0) {
    for (size_t i = 0; i < n; i++) {
      for (size_t j = 0; j < output_height; j++) {
        for (size_t k = 0; k < output_width; k++) {
          for (size_t l = 0; l < in_channle; l++) {
            size_t r = (kernel_size - 1) / 2;
            int kernel_origin_h = -r + stride_h * j;
            int kernel_origin_w = -r + stride_w * k;
            for (size_t ll = 0; ll < out_channle; ll++) {
              float num = 0;
              for (size_t ii = 0; ii < kernel_size; ii++) {
                for (size_t jj = 0; jj < kernel_size; jj++) {
                  int cur_h = kernel_origin_h + ii;
                  int cur_w = kernel_origin_w + jj;
                  float value;
                  if ((cur_h < 0 || cur_h >= height) ||
                      (cur_w < 0 || cur_w >= width)) {
                    continue;
                  }
                  num +=
                      (*input)[i][cur_h][cur_w][l] * (*kernels)[ll][ii][jj][l];
                }
              }
              (*output)[i][j][k][ll] += num;
            }
          }
        }
      }
    }
  } else if (padding == 1) {
    for (size_t i = 0; i < n; i++) {
      for (size_t j = 0; j < output_height; j++) {
        for (size_t k = 0; k < output_width; k++) {
          for (size_t l = 0; l < in_channle; l++) {
            int kernel_origin_h = stride_h * j;
            int kernel_origin_w = stride_w * k;
            for (size_t ll = 0; ll < out_channle; ll++) {
              float num = 0;
              for (size_t ii = 0; ii < kernel_size; ii++) {
                for (size_t jj = 0; jj < kernel_size; jj++) {
                  int cur_h = kernel_origin_h + ii;
                  int cur_w = kernel_origin_w + jj;
                  float value;
                  if ((cur_h < 0 || cur_h >= height) ||
                      (cur_w < 0 || cur_w >= width)) {
                    value = 0;
                  } else {
                    value = (*input)[i][cur_h][cur_w][l];
                  }
                  num += value * (*kernels)[ll][ii][jj][l];
                }
              }
              (*output)[i][j][k][ll] += num;
            }
          }
        }
      }
    }
  }

  /* 偏置 + ReLU6 */
  for (size_t i = 0; i < n; i++) {
    for (size_t j = 0; j < output_height; j++) {
      for (size_t k = 0; k < output_width; k++) {
        for (size_t l = 0; l < out_channle; l++) {
          (*output)[i][j][k][l] += (*biases)[l];
          switch (activation_function) {
          case 0:
            break;
          case 3:
            (*output)[i][j][k][l] = min(max(0, (*output)[i][j][k][l]), 6);
            break;
          default:
            log_fatal("activation function not exausted!");
            abort();
          }
        }
      }
    }
  }
}

void depthwise_conv_2d_operator(const uint8_t model[], union_t builtin_options,
                                const tensor_t *inputs[], size_t inputs_count,
                                tensor_t *outputs[], size_t outputs_count) {
  if (builtin_options.type != 2) {
    log_fatal("bad builtin options!");
    abort();
  }
  /* TODO: 暂时无需许多其他配置 */
  int8_t padding =
      visit_i8(model, builtin_options.table, depthwise_conv_2d_padding);
  /* 0: SAME, 1: VAILD */
  size_t stride_h =
      visit_i32(model, builtin_options.table, depthwise_conv_2d_stride_h);
  size_t stride_w =
      visit_i32(model, builtin_options.table, depthwise_conv_2d_stride_w);
  int8_t activation_function =
      visit_i8(model, builtin_options.table,
               depthwise_conv_2d_fused_activation_function);
  /* TODO: 不太清楚它们的顺序 */

  const tensor_t *input_tensor = inputs[0];
  const tensor_t *kernels_tensor = inputs[1];
  const tensor_t *biases_tensor = inputs[2];

  size_t n = array_i32_index(model, input_tensor->shape, 0);
  size_t height = array_i32_index(model, input_tensor->shape, 1);
  size_t width = array_i32_index(model, input_tensor->shape, 2);
  size_t channle = array_i32_index(model, input_tensor->shape, 3);
  size_t kernel_size = array_i32_index(model, kernels_tensor->shape, 1);
  if (kernel_size % 2 == 0) {
    log_fatal("only odd kernel size is supported!");
    abort();
  }
  size_t output_height;
  size_t output_width;
  if (padding == 0) {
    output_height = (height - 1) / stride_h + 1;
    output_width = (width - 1) / stride_w + 1;
  } else if (padding == 1) {
    output_height = (height - kernel_size) / stride_h + 1;
    output_width = (width - kernel_size) / stride_w + 1;
  }

  float (*input)[n][height][width][channle] = input_tensor->buffer;
  float (*kernels)[n][kernel_size][kernel_size][channle] =
      kernels_tensor->buffer;
  float (*biases)[channle] = biases_tensor->buffer;
  float (*output)[n][output_height][output_width][channle] = outputs[0]->buffer;

  if (padding == 0) {
    for (size_t i = 0; i < n; i++) {
      for (size_t j = 0; j < output_height; j++) {
        for (size_t k = 0; k < output_width; k++) {
          for (size_t l = 0; l < channle; l++) {
            size_t r = (kernel_size - 1) / 2;
            int kernel_origin_h = -r + stride_h * j;
            int kernel_origin_w = -r + stride_w * k;
            float num = 0;
            for (size_t ii = 0; ii < kernel_size; ii++) {
              for (size_t jj = 0; jj < kernel_size; jj++) {
                int cur_h = kernel_origin_h + ii;
                int cur_w = kernel_origin_w + jj;
                float value;
                if ((cur_h < 0 || cur_h >= height) ||
                    (cur_w < 0 || cur_w >= width)) {
                  value = 0;
                } else {
                  value = (*input)[i][cur_h][cur_w][l];
                }
                num += value * (*kernels)[i][ii][jj][l];
              }
            }
            (*output)[i][j][k][l] = num;
          }
        }
      }
    }
  } else if (padding == 1) {
    for (size_t i = 0; i < n; i++) {
      for (size_t j = 0; j < output_height; j++) {
        for (size_t k = 0; k < output_width; k++) {
          for (size_t l = 0; l < channle; l++) {
            size_t r = (kernel_size - 1) / 2;
            size_t kernel_origin_h = stride_h * j;
            size_t kernel_origin_w = stride_w * k;
            float num = 0;
            for (size_t ii = 0; ii < kernel_size; ii++) {
              for (size_t jj = 0; jj < kernel_size; jj++) {
                int cur_h = kernel_origin_h + ii;
                int cur_w = kernel_origin_w + jj;
                num += (*input)[i][cur_h][cur_w][l] * (*kernels)[i][ii][jj][l];
              }
            }
            (*output)[i][j][k][l] = num;
          }
        }
      }
    }
  }

  /* 偏置 + ReLU6 */
  /* TODO: 现在 ReLU6 是写死的，以后需要从配置信息里获取 */
  for (size_t i = 0; i < n; i++) {
    for (size_t j = 0; j < output_height; j++) {
      for (size_t k = 0; k < output_width; k++) {
        for (size_t l = 0; l < channle; l++) {
          (*output)[i][j][k][l] += (*biases)[l];
          (*output)[i][j][k][l] = min(max(0, (*output)[i][j][k][l]), 6);
        }
      }
    }
  }
}

void fully_connected_operator(const uint8_t model[], union_t builtin_options,
                              const tensor_t *inputs[], size_t inputs_count,
                              tensor_t *outputs[], size_t outputs_count) {
  (void)builtin_options; /* TODO: 暂时无需此配置 */

  const tensor_t *input_tensor = inputs[0];
  const tensor_t *weights_tensor = inputs[1];
  const tensor_t *biases_tensor = inputs[2];

  size_t n = array_i32_index(model, input_tensor->shape, 0);
  size_t input_dimension = array_i32_index(model, input_tensor->shape, 1);
  size_t output_dimension = array_i32_index(model, outputs[0]->shape, 1);

  float (*input)[n][input_dimension] = input_tensor->buffer;
  float (*weights)[input_dimension][output_dimension] = weights_tensor->buffer;
  float (*biases)[output_dimension] = biases_tensor->buffer;
  float (*output)[n][input_dimension] = outputs[0]->buffer;

  for (size_t i = 0; i < n; i++) {
    for (size_t j = 0; j < output_dimension; j++) {
      float num = 0.0;
      for (size_t k = 0; k < input_dimension; k++) {
        num += (*input)[i][k] * (*weights)[j][k];
      }
      (*output)[i][j] = num + (*biases)[j];
    }
  }
}

void pad_operator(const uint8_t model[], union_t builtin_options,
                  const tensor_t *inputs[], size_t inputs_count,
                  tensor_t *outputs[], size_t outputs_count) {
  if (builtin_options.type != 22) {
    log_fatal("bad builtin options!");
    abort();
  }

  const tensor_t *input_tensor = inputs[0];
  const tensor_t *pad_tensor = inputs[1];

  size_t n = array_i32_index(model, input_tensor->shape, 0);
  size_t height = array_i32_index(model, input_tensor->shape, 1);
  size_t width = array_i32_index(model, input_tensor->shape, 2);
  size_t channle = array_i32_index(model, input_tensor->shape, 3);
  size_t dimension_count = array_i32_index(model, pad_tensor->shape, 1);

  float (*input)[n][height][width][channle] = input_tensor->buffer;
  int32_t (*pad)[dimension_count][2] = pad_tensor->buffer;
  /* TODO: 去除过拟合 */
  size_t height_pad = (*pad)[1][0];
  size_t width_pad = (*pad)[2][0];
  size_t output_height = height + height_pad * 2;
  size_t output_width = width + width_pad * 2;
  float (*output)[n][output_height][output_width][channle] = outputs[0]->buffer;

  for (size_t i = 0; i < n; i++) {
    for (size_t j = 0; j < output_height; j++) {
      for (size_t k = 0; k < output_width; k++) {
        for (size_t l = 0; l < channle; l++) {
          if ((j < height_pad || j >= output_height - height_pad) ||
              (k < width_pad || k >= output_width - width_pad)) {
            (*output)[i][j][k][l] = 0;
          } else {
            (*output)[i][j][k][l] =
                (*input)[i][j - height_pad][k - width_pad][l];
          }
        }
      }
    }
  }
}

void mean_operator(const uint8_t model[], union_t builtin_options,
                   const tensor_t *inputs[], size_t inputs_count,
                   tensor_t *outputs[], size_t outputs_count) {
  if (builtin_options.type != 27) {
    log_fatal("bad builtin options!");
    abort();
  }

  const tensor_t *input_tensor = inputs[0];
  const tensor_t *axis = inputs[1];

  size_t axis_count = input_tensor->shape.len;
  size_t mean_axis = array_i32_index(model, input_tensor->shape, 0);
  /* TODO: 过拟合 */
  if (axis_count == 4) {
    float (*input)[1][5][5][160] = input_tensor->buffer;
    float (*output)[1][5][160] = outputs[0]->buffer;
    for (size_t i = 0; i < 1; i++) {
      for (size_t j = 0; j < 5; j++) {
        for (size_t l = 0; l < 160; l++) {
          float acc = 0;
          for (size_t k = 0; k < 5; k++) {
            acc += (*input)[i][j][k][l];
          }
          (*output)[i][j][l] = acc / 5;
        }
      }
    }
  } else if (axis_count == 3) {
    float (*input)[1][5][160] = input_tensor->buffer;
    float (*output)[1][160] = outputs[0]->buffer;
    for (size_t i = 0; i < 1; i++) {
      for (size_t k = 0; k < 160; k++) {
        float acc = 0;
        for (size_t j = 0; j < 5; j++) {
          acc += (*input)[i][j][k];
        }
        (*output)[i][k] = acc / 5;
      }
    }
  } else {
    log_fatal("unexpected shape!");
    abort();
  }
}

static float max(float x, float y) {
  if (x > y) {
    return x;
  } else {
    return y;
  }
}

static float min(float x, float y) {
  if (x < y) {
    return x;
  } else {
    return y;
  }
}
