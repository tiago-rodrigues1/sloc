#ifndef PRINTER_HPP
#define PRINTER_HPP

#include <vector>
#include <string>
#include "sloc_definitions.hpp"

std::string get_type(lang_type_e type);
void print_average(count_t atribute, count_t total_lines);
void print_data(std::vector<FileInfo>& db);
void print_sum(const std::vector<FileInfo>& db, LineCounter& sum_total);
void print_result(std::vector<FileInfo>& db, LineCounter& sum_total);

#endif