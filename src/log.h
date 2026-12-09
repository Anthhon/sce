#ifndef LOG_H_
#define LOG_H_

#include <stdio.h>
#include <stdlib.h>

// Ansii escape codes
#define ANSI_RESET  "\x1b[0m"
#define ANSI_BOLD   "\x1b[1m"
#define ANSI_YELLOW "\x1b[33m"
#define ANSI_CYAN   "\x1b[36m"
#define ANSI_RED    "\x1b[31m"
#define ANSI_GREEN  "\x1b[32m"

// Log macros
#define LOG_WRN(...) fprintf(stderr, ANSI_BOLD ANSI_YELLOW "[wrn]" ANSI_RESET " sce: " __VA_ARGS__)
#define LOG_INF(...) fprintf(stdout, ANSI_BOLD ANSI_CYAN   "[inf]" ANSI_RESET " sce: " __VA_ARGS__)
#define LOG_ERR(...) fprintf(stderr, ANSI_BOLD ANSI_RED    "[err]" ANSI_RESET " sce: " __VA_ARGS__)
#define LOG_CRT(ec, ...) do { \
    fprintf(stderr, ANSI_BOLD ANSI_RED "[crt]" ANSI_RESET " sce: " __VA_ARGS__); \
    exit(ec); \
} while(0)

#ifdef TOGGLE_DEBUG
#define LOG_DBG(...) fprintf(stderr, ANSI_BOLD ANSI_GREEN  "[dbg]" ANSI_RESET " kart: " __VA_ARGS__)
#define DEBUG_BLOCK(...) __VA_ARGS__
#else
#define LOG_DBG(...)
#define DEBUG_BLOCK(...) 
#endif

#endif // LOG_H_
