#pragma once

#define UART0 0x10000000L
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))
#define PANIC(msg) panic(msg, __FILE__, __LINE__)

void kprintf(const char* fmt, ...);
void panic(const char* msg, const char* file, int line);
