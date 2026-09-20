// alloc_counter.hpp -- counters filled in by my replacement operator new
#pragma once
#include <cstddef>

extern std::size_t g_big_news;    // how many blocks of >= 1 MiB
extern std::size_t g_big_bytes;   // and how many bytes in them
extern bool        g_trace;       // print each big block as it happens
