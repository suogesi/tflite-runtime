#include "debug_model.h"
#include "log.h"
#include "operator.h"
#include "struct/buffer.h"
#include "struct/operator.h"
#include "struct/operator_code.h"
#include "struct/schema.h"
#include "struct/subgraph.h"
#include "struct/tensor.h"
#include "tensor.h"
#include "type/array.h"
#include "type/table.h"
#include "type/tables.h"
#include "utils.h"
#include "visit.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static size_t count_tensors(const uint8_t model[], tables_t subgraphs);
static void collect_tensors_metadata(const uint8_t model[], tables_t subgraphs,
                                     tensor_t out[], size_t tensors_count);
static void allocate_tensors(const uint8_t model[], tables_t subgraphs,
                             tables_t buffers, tensor_t out[],
                             size_t tensors_count);
static tensor_t *find_tensor_by_id(tensor_t tensors[], size_t tensors_count,
                                   size_t id);
static bool try_calculate_graph(const uint8_t model[], table_t subgraph,
                                tables_t operator_codes, tensor_t tensors[],
                                size_t tensors_count);
static bool all_graphs_calculated(const tensor_t tensors[],
                                  size_t tensors_count);
static bool try_calculate_operator(const uint8_t model[],
                                   tables_t operator_codes,
                                   tables_t subgraph_tensors, table_t operator,
                                   tensor_t tensors[], size_t tensors_count);
static bool all_operators_calculated(const uint8_t model[],
                                     tables_t subgraph_tensors,
                                     tables_t operators, tensor_t tensors[],
                                     size_t tensors_count);
static size_t tensor_size_in(const uint8_t model[], array_i32_t shape);

int main(void) {
  /* 计算 tensor 数量 */
  table_t schema = parse_i32(model, 0);
  tables_t subgraphs = visit_tables(model, schema, schema_subgraphs);
  if (subgraphs.len != 1) {
    log_fatal("only 1 subgraph supported in this demo!");
    abort();
  }
  size_t tensors_count = count_tensors(model, subgraphs);

  /* tensor 元信息 */
  tensor_t tensors[tensors_count];
  collect_tensors_metadata(model, subgraphs, tensors, tensors_count);

  /* 为 tensor 分配空间 */
  tables_t buffers = visit_tables(model, schema, schema_buffers);
  allocate_tensors(model, subgraphs, buffers, tensors, tensors_count);

  /* 检查图结构 */
  table_t subgraph = tables_index(model, subgraphs, 0);
  tables_t tensors_field = visit_tables(model, subgraph, subgraph_tensors);
  array_i32_t inputs = visit_array_i32(model, subgraph, subgraph_inputs);
  if (inputs.len != 1) {
    log_fatal("only 1 input tensor supported in this demo!");
    abort();
  }
  array_i32_t outputs = visit_array_i32(model, subgraph, subgraph_outputs);
  if (outputs.len != 1) {
    log_fatal("only 1 output tensor supported in this demo!");
    abort();
  }

  /* 设置输入 tensor */
  size_t input_index = array_i32_index(model, inputs, 0);
  table_t input_tensor_field = tables_index(model, tensors_field, input_index);
  size_t input_id = visit_u32(model, input_tensor_field, tensor_buffer);
  tensor_t *input = find_tensor_by_id(tensors, tensors_count, input_id);
  float input_example[1][4][4][2] = {{
      {{0.1, 0.2}, {0.3, 0.4}, {0.5, 0.6}, {0.7, 0.8}},
      {{0.1, 0.2}, {0.3, 0.4}, {0.5, 0.6}, {0.7, 0.8}},
      {{0.1, 0.2}, {0.3, 0.4}, {0.5, 0.6}, {0.7, 0.8}},
      {{0.1, 0.2}, {0.3, 0.4}, {0.5, 0.6}, {0.7, 0.8}},
  }};
  memcpy(input->buffer, &input_example, sizeof(input_example));
  input->calculated = true;

  /* 计算循环 */
  tables_t operator_codes = visit_tables(model, schema, schema_operator_codes);
  while (!all_graphs_calculated(tensors, tensors_count)) {
    for (size_t i = 0;; i++) {
      if (i >= subgraphs.len) {
        log_fatal("cannot advance calculation!");
        abort();
      }
      table_t subgraph = tables_index(model, subgraphs, i);
      if (try_calculate_graph(model, subgraph, operator_codes, tensors,
                              tensors_count)) {
        break;
      }
    }
  }

  /* 检查输出张量 */
  size_t output_index = array_i32_index(model, outputs, 0);
  table_t output_tensor_field =
      tables_index(model, tensors_field, output_index);
  size_t output_id = visit_u32(model, output_tensor_field, tensor_buffer);
  tensor_t *output = find_tensor_by_id(tensors, tensors_count, output_id);
  log_info("output[0] = %f", ((float *)output->buffer)[0]);
  log_info("output[1] = %f", ((float *)output->buffer)[1]);

  return 0;
}

static size_t count_tensors(const uint8_t model[], tables_t subgraphs) {
  size_t count = 0;
  for (size_t i = 0; i < subgraphs.len; i++) {
    table_t subgraph = tables_index(model, subgraphs, i);
    tables_t tensors = visit_tables(model, subgraph, subgraph_tensors);
    count += tensors.len;
  }
  return count;
}

static void collect_tensors_metadata(const uint8_t model[], tables_t subgraphs,
                                     tensor_t out[], size_t tensors_count) {
  size_t cur = 0;
  for (size_t i = 0; i < subgraphs.len; i++) {
    table_t subgraph = tables_index(model, subgraphs, i);
    tables_t tensors = visit_tables(model, subgraph, subgraph_tensors);
    /* TODO: 此处的张量在子图间应当是有重叠的 */
    for (size_t j = 0; j < tensors.len; j++) {
      if (cur >= tensors_count) {
        log_fatal("index out of bound!");
        abort();
      }
      table_t tensor = tables_index(model, tensors, j);
      uint32_t buffer = visit_u32(model, tensor, tensor_buffer);
      array_i32_t shape = visit_array_i32(model, tensor, tensor_shape);
      out[cur].id = buffer;
      out[cur].shape = shape;
      cur++;
    }
  }
}

static void allocate_tensors(const uint8_t model[], tables_t subgraphs,
                             tables_t buffers, tensor_t out[],
                             size_t tensors_count) {
  size_t used = 0;
  for (size_t i = 0; i < tensors_count; i++) {
    table_t buffer = tables_index(model, buffers, out[i].id);
    array_u8_t data = visit_array_u8(model, buffer, buffer_data);
    if (data.len != 0) {
      out[i].buffer =
          (void *)&model[data.location]; // SAFETY:
                                         // 程序的其他部分保证不会更改输入张量。
      out[i].calculated = true;
      continue;
    }
    out[i].calculated = false;
    size_t size = tensor_size_in(model, out[i].shape);
    out[i].buffer = malloc(size);
  }
}

static tensor_t *find_tensor_by_id(tensor_t tensors[], size_t tensors_count,
                                   size_t id) {
  for (size_t i = 0; i < tensors_count; i++) {
    if (tensors[i].id == id) {
      return &tensors[i];
    }
  }
  log_fatal("invaild id %zu!", id);
  abort();
}

static size_t tensor_size_in(const uint8_t model[], array_i32_t shape) {
  size_t size = 1;
  for (size_t i = 0; i < shape.len; i++) {
    size *= array_i32_index(model, shape, i);
  }
  return size * sizeof(float); /* TODO: 处理量化 */
}

static bool try_calculate_graph(const uint8_t model[], table_t subgraph,
                                tables_t operator_codes, tensor_t tensors[],
                                size_t tensors_count) {
  tables_t self_tensors = visit_tables(model, subgraph, subgraph_tensors);
  /* 检查输出是否均已计算 */
  array_i32_t outputs = visit_array_i32(model, subgraph, subgraph_outputs);
  for (size_t i = 0; i < outputs.len; i++) {
    size_t index = array_i32_index(model, outputs, i);
    table_t tensor = tables_index(model, self_tensors, index);
    size_t id = visit_u32(model, tensor, tensor_buffer);
    if (!find_tensor_by_id(tensors, tensors_count, id)->calculated) {
      goto break_outputs;
    }
  }
  return false;
break_outputs:;

  /* 检查输入是否已全部计算 */
  array_i32_t inputs = visit_array_i32(model, subgraph, subgraph_inputs);
  for (size_t i = 0; i < inputs.len; i++) {
    size_t index = array_i32_index(model, inputs, i);
    table_t tensor = tables_index(model, self_tensors, index);
    size_t id = visit_u32(model, tensor, tensor_buffer);
    if (!find_tensor_by_id(tensors, tensors_count, id)->calculated) {
      return false;
    }
  }

  /* 开始计算 */
  tables_t operators = visit_tables(model, subgraph, subgraph_operators);
  while (!all_operators_calculated(model, self_tensors, operators, tensors,
                                   tensors_count)) {
    for (size_t i = 0;; i++) {
      if (i >= operators.len) {
        log_fatal("cannot advance calculation!");
        abort();
      }
      table_t operator = tables_index(model, operators, i);
      if (try_calculate_operator(model, operator_codes, self_tensors, operator,
                                 tensors, tensors_count)) {
        break;
      }
    }
  }

  return true;
}

static bool all_graphs_calculated(const tensor_t tensors[],
                                  size_t tensors_count) {
  for (size_t i = 0; i < tensors_count; i++) {
    if (!tensors[i].calculated) {
      return false;
    }
  }
  return true;
}

static bool try_calculate_operator(const uint8_t model[],
                                   tables_t operator_codes,
                                   tables_t subgraph_tensors, table_t operator,
                                   tensor_t tensors[], size_t tensors_count) {
  static size_t debug_index = 0;
  /* 收集输出 */
  array_i32_t outputs = visit_array_i32(model, operator, operator_outputs);
  tensor_t *output_tensors[outputs.len];
  for (size_t i = 0; i < outputs.len; i++) {
    size_t index = array_i32_index(model, outputs, i);
    table_t tensor = tables_index(model, subgraph_tensors, index);
    size_t id = visit_u32(model, tensor, tensor_buffer);
    output_tensors[i] = find_tensor_by_id(tensors, tensors_count, id);
  }

  /* 检查输出是否均已计算 */
  bool all_calculated = true;
  for (size_t i = 0; i < outputs.len; i++) {
    if (!output_tensors[i]->calculated) {
      all_calculated = false;
      break;
    }
  }
  if (all_calculated) {
    return false;
  }

  /* 收集输入 */
  array_i32_t inputs = visit_array_i32(model, operator, operator_inputs);
  const tensor_t *input_tensors[inputs.len];
  for (size_t i = 0; i < inputs.len; i++) {
    size_t index = array_i32_index(model, inputs, i);
    table_t tensor = tables_index(model, subgraph_tensors, index);
    size_t id = visit_u32(model, tensor, tensor_buffer);
    input_tensors[i] = find_tensor_by_id(tensors, tensors_count, id);
  }

  /* 检查输入是否未计算 */
  for (size_t i = 0; i < inputs.len; i++) {
    if (!input_tensors[i]->calculated) {
      return false;
    }
  }

  /* 算子 */
  uint32_t operator_code_index =
      visit_u32(model, operator, operator_opcode_index);
  table_t operator_code =
      tables_index(model, operator_codes, operator_code_index);
  int32_t builtin_code =
      visit_i32(model, operator_code, operator_code_builtin_code);
  operator_t operator_func = find_operator(builtin_code);

  /* 算子配置信息 */
  /* TODO: 看起来还有第二个配置信息，暂时可以只使用这个 */
  union_t builtin_options =
      visit_union(model, operator, operator_builtin_options);

  /* 计算 */
  operator_func(model, builtin_options, input_tensors, inputs.len,
                output_tensors, outputs.len);

  /* 标记所有输出为已计算 */
  for (size_t i = 0; i < outputs.len; i++) {
    output_tensors[i]->calculated = true;
  }
  return true;
}

static bool all_operators_calculated(const uint8_t model[],
                                     tables_t subgraph_tensors,
                                     tables_t operators, tensor_t tensors[],
                                     size_t tensors_count) {
  for (size_t i = 0; i < operators.len; i++) {
    table_t operator = tables_index(model, operators, i);
    array_i32_t outputs = visit_array_i32(model, operator, operator_outputs);
    for (size_t j = 0; j < outputs.len; j++) {
      size_t index = array_i32_index(model, outputs, j);
      table_t tensor = tables_index(model, subgraph_tensors, index);
      size_t id = visit_u32(model, tensor, tensor_buffer);
      if (!find_tensor_by_id(tensors, tensors_count, id)->calculated) {
        return false;
      }
    }
  }
  return true;
}
