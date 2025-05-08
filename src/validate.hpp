#ifndef VALIDATE_HPP
#define VALIDATE_HPP
#include "file_info.hpp"

void validate_order_option(char order_option, RunningOpt& run_options);
void validate_options(char* argv[], const int argc, RunningOpt& run_options);
void validate_arguments(int argc, char* argv[], RunningOpt& run_options);


#endif