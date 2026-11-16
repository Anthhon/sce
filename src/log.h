#ifndef LOG_H_
#define LOG_H_

#include <stdio.h>

// Ansii escape codes
#define ANSI_RESET  "\x1b[0m"
#define ANSI_BOLD   "\x1b[1m"
#define ANSI_YELLOW "\x1b[33m"
#define ANSI_CYAN   "\x1b[36m"
#define ANSI_RED    "\x1b[31m"

// Log macros
#define LOG_WRN(...)  fprintf(stderr, ANSI_BOLD ANSI_YELLOW  "[wrn]" ANSI_RESET " sce: " __VA_ARGS__)
#define LOG_INF(...)  fprintf(stdout, ANSI_BOLD ANSI_CYAN    "[inf]" ANSI_RESET " sce: " __VA_ARGS__)
#define LOG_ERR(...)  fprintf(stderr, ANSI_BOLD ANSI_RED     "[err]" ANSI_RESET " sce: " __VA_ARGS__);
#define LOG_CRT(ec, ...)  fprintf(stderr, ANSI_BOLD ANSI_RED "[crt]" ANSI_RESET " sce: " __VA_ARGS__); exit(ec)

#endif // LOG_H_
