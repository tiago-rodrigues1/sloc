#include <algorithm>
#include <array>
#include <iomanip>
#include <iostream>
#include <ostream>

#include "printer.hpp"

/**
 * @struct OutputConfig
 *
 * Contains column widths, table width, header labels, and margin spacing
 * to control the alignment and layout of printed output.
 */
struct OutputConfig {
  size_t filename_col_width { 20 };
  size_t cols_width { 12 };
  size_t table_width { 132 };
  size_t max_filename_col_width { (size_t)(table_width * 0.35) };
  std::array<std::string, 7> headers {"Filename", "Language", "Comments", "Doc Comments", "Blank", "Code", "# of lines"};
  int margin { 2 };
};


/** 
 * Adjusts the column widths in the OutputConfig struct according to
 * the longest filename and user preferences (e.g., showing full paths).
 * 
 * @param config Output configuration to modify.
 * @param db Vector of FileInfo objects to inspect.
 * @param run_options User options structure containing the flag to display the full file path.
 */
void calculate_widths(OutputConfig& config, std::vector<FileInfo>& db, RunningOpt& run_options) {
  for (const auto& file : db) {
    config.filename_col_width = std::max(config.filename_col_width, file.filename.size());
  }

  if (config.filename_col_width > config.max_filename_col_width && !run_options.show_full_path) {
    config.filename_col_width = config.max_filename_col_width;
  }

  if(run_options.show_full_path){
    config.table_width = config.filename_col_width + config.margin + (config.cols_width + config.margin) * (config.headers.size() - 1);
  }
  
  config.cols_width = ((config.table_width - (config.filename_col_width)) / (config.headers.size()));
}
/**
 * Prints a horizontal ('-') separator line based on table width.
 * 
 * @param config Output configuration that defines the table width.
 */
void print_separator(const OutputConfig& config) {
  std::cout << std::setfill('-') << std::setw(config.table_width + config.margin) << "" << '\n';
}

/** 
 * Uses OutputConfig to align and label each column.
 * 
 * @param config Output configuration for formatting.
 */
void print_header(const OutputConfig& config) {
  print_separator(config);

  for (size_t i { 0 }; i < config.headers.size(); ++i) {
    std::cout << std::left;

    if (i == 0) {
      std::cout << std::setw(config.filename_col_width + config.margin);
    } else {
      std::cout << std::setw(config.cols_width + config.margin);
    }

    std::cout << std::setfill(' ') << config.headers[i];
  }

  std::cout << '\n';
  print_separator(config);
}

/**
 * Converts a lang_type_e enum into a string.
 * 
 * @param type Enum value representing the language.
 * @return Corresponding language name as a string.
 */
std::string get_type(lang_type_e type) {
  switch (type) {
  case 0:
    return "C";
    break;
  case 1:
    return "C++";
  case 2:
    return "C/C++ header";
  case 3:
    return "C++ header";
  default:
    return "";
    break;
  }
}
/**
 * This function calculates the percentage of the specified attribute (e.g., comments)
 * relative to the total number of lines in the file, then formats it as a string. 
 *
 * @param attribute The partial count (e.g., comments).
 * @param total_lines Total number of lines in the file.
 * @return Formatted string showing the average of the atribute as a percentage.
 */
std::string get_value(count_t atribute, count_t total_lines) {
  std::ostringstream oss;
  double result = ((double)atribute / (double)total_lines) * 100;
  oss << atribute;
  oss << "(" << std::fixed << std::setprecision(2) << result << "%)";

  return oss.str();
}

/**
 * Truncates filenames if they exceed the max column width,
 * and accumulates totals into the LineCounter provided.
 *
 * @param config Output configuration.
 * @param db Vector of FileInfo objects.
 * @param sum_total Structure where line totals are accumulated.
 * @param run_options User-provided options.
 */
void print_data(const OutputConfig& config, std::vector<FileInfo>& db, LineCounter& sum_total, RunningOpt& run_options) {
  for (size_t i { 0 }; i < db.size(); ++i) {
    sum_total.n_comments += db[i].n_comments;
    sum_total.n_loc += db[i].n_loc;
    sum_total.n_doc_comments += db[i].n_doc_comments;
    sum_total.n_blank += db[i].n_blank;
    sum_total.n_lines += db[i].n_lines;

    const FileInfo& file { db[i] };

    std::string type = get_type(file.type);

    std::cout << std::setfill(' ');

    std::string new_filename = file.filename;

    if (new_filename.size() > config.max_filename_col_width && !run_options.show_full_path) {
      int chars_to_erase = new_filename.size() - (config.max_filename_col_width - 3);
      new_filename.erase(0, chars_to_erase);
      new_filename.insert(0, "...");
    }

    std::cout << std::left << std::setw(config.filename_col_width + config.margin) << new_filename;
    std::cout << std::left << std::setw(config.cols_width + config.margin) << type;
    std::cout << std::left << std::setw(config.cols_width + config.margin) << get_value(file.n_comments, file.n_lines);
    std::cout << std::left << std::setw(config.cols_width + config.margin) << get_value(file.n_doc_comments, file.n_lines);
    std::cout << std::left << std::setw(config.cols_width + config.margin) << get_value(file.n_blank, file.n_lines);
    std::cout << std::left << std::setw(config.cols_width + config.margin) << get_value(file.n_loc, file.n_lines);
    std::cout << std::left << std::setw(config.cols_width + config.margin) << file.n_lines;

    std::cout << '\n';
  }
}

/**
 * Prints a summary row (SUM) of all line counts at the end.
 *
 * @param config Output configuration.
 * @param db Vector of FileInfo objects (not directly used here).
 * @param sum_total Accumulated totals from all files.
 */
void print_sum(const OutputConfig& config, const std::vector<FileInfo>& db, const LineCounter& sum_total) {
  print_separator(config);
  
  std::cout << std::left << std::setw(config.filename_col_width + config.margin) << std::setfill(' ') << "SUM";
  std::cout << std::left << std::setw(config.cols_width + config.margin) << std::setfill(' ') << ' ';
  std::cout << std::left << std::setw(config.cols_width + config.margin) << std::setfill(' ') << sum_total.n_comments;
  std::cout << std::left << std::setw(config.cols_width + config.margin) << std::setfill(' ') << sum_total.n_doc_comments;
  std::cout << std::left << std::setw(config.cols_width + config.margin) << std::setfill(' ') << sum_total.n_blank;
  std::cout << std::left << std::setw(config.cols_width + config.margin) << std::setfill(' ') << sum_total.n_loc;
  std::cout << std::left << std::setw(config.cols_width + config.margin) << std::setfill(' ') << sum_total.n_lines;

  std::cout << '\n';
  print_separator(config);
}

/**
 * Prints the file count, headers, per-file data, and totals.
 *
 * @param db Vector of FileInfo objects.
 * @param sum_total LineCounter structure used to accumulate totals.
 * @param run_options Options controlling output behavior.
 */

void print_result(std::vector<FileInfo>& db, LineCounter& sum_total, RunningOpt& run_options) {
  OutputConfig config;

  std::cout << "Files processed: " << db.size() << "\n";
  
  calculate_widths(config, db, run_options);
  print_header(config);
  print_data(config, db, sum_total, run_options);
  print_sum(config, db, sum_total);
}
