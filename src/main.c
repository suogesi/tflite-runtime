#include "interpret.h"
#include "log.h"
#include "model.h"
#include "struct/schema.h"
#include "utils.h"
#include "visit.h"
#include <stdint.h>
#include <stdio.h>

int main(void) {
  void *tensor_buffers[4] = {0};
  size_t root = parse_i32(model, 0);
  size_t version_location = visit(model, root, version);
  uint32_t version = as_u32(model, version_location);
  log_info("version: %u", version);
  return 0;
}
