#pragma once

#define PANIC(msg) panic(msg, __FILE__, __LINE__)

void kprintf(const char* fmt, ...);
void panic(const char* msg, const char* file, int line);
