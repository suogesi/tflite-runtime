#ifndef LOG_H
#define LOG_H

#define log_inner(format, ...)                                                 \
  fprintf(stderr,                                                              \
          "\x1b[90m[INNER] " format "\x1b[0m\n" __VA_OPT__(, ) __VA_ARGS__)

#define log_info(format, ...)                                                  \
  printf(stderr,                                                               \
         "\x1b[93m[INFO] " format "\x1b[0m\n" __VA_OPT__(, ) __VA_ARGS__)

#define log_fatal(format, ...)                                                 \
  printf(stderr,                                                               \
         "\x1b[91m[FATAL] " format "\x1b[0m\n" __VA_OPT__(, ) __VA_ARGS__)

#endif /* LOG_H */
