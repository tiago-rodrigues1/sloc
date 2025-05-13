#ifndef PRINTER_HPP
#define PRINTER_HPP

#include <vector>
#include <string>
#include "sloc_definitions.hpp"

void print_result(std::vector<FileInfo>& db, LineCounter& sum_total, RunningOpt& run_options);

#endif