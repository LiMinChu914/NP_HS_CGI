#pragma once
#ifndef DEBUG
#define DEBUG_BLOCK(statement)
#define PRINT_FILE_LINE(expression)
#else
#include <iostream>
#define DEBUG_BLOCK(statement) do { statement } while (0)
#define PRINT_FILE_LINE(expression) (std::cerr << __FILE__ << ":" << __LINE__ << " " << expression << std::endl)
#endif