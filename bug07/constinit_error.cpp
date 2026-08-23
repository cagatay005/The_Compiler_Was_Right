// constinit_error.cpp -- constinit on the ORIGINAL Logger: a compile error, by design
#include "logger.hpp"

constinit Logger g_log2;  // error: Logger() is not constexpr
