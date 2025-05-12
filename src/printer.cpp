#include <iomanip>
#include <iostream>
#include "printer.hpp"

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

void print_average(count_t atribute, count_t total_lines) {
  double result = ((double)atribute / (double)total_lines) * 100;
  std::cout << "(" << std::fixed << std::setprecision(2) << result << "%)";
}

void print_data(std::vector<FileInfo>& db) {

  for (const auto& file : db) {
    std::string type = get_type(file.type);
    std::cout << std::left << std::setw(20) << std::setfill(' ') << file.filename;
    std::cout << std::left << std::setw(13) << std::setfill(' ') << type;

    std::cout << std::right << std::setw(2) << file.n_comments;
    print_average(file.n_comments, file.n_lines);
    std::cout << std::setw(6) << " ";

    std::cout << std::right << std::setw(2) << file.n_doc_comments;
    print_average(file.n_doc_comments, file.n_lines);
    std::cout << std::setw(6) << " ";

    std::cout << std::right << std::setw(2) << file.n_blank;
    print_average(file.n_blank, file.n_lines);
    std::cout << std::setw(6) << " ";

    std::cout << std::right << std::setw(2) << file.n_loc;
    print_average(file.n_loc, file.n_lines);
    std::cout << std::setw(6) << " ";

    std::cout << std::right << std::setw(4) << std::setfill(' ') << file.n_lines;
    std::cout << "\n";
  }
}

void print_sum(const std::vector<FileInfo>& db, LineCounter& sum_total) {

  for (size_t i{ 0 }; i < db.size(); ++i) {
    sum_total.n_comments += db[i].n_comments;
    sum_total.n_loc += db[i].n_loc;
    sum_total.n_doc_comments += db[i].n_doc_comments;
    sum_total.n_blank += db[i].n_blank;
    sum_total.n_lines += db[i].n_lines;
  }

  std::cout << std::left << std::setw(19) << std::setfill(' ') << "SUM";
  std::cout << std::right << std::setw(16) << std::setfill(' ') << sum_total.n_comments;
  std::cout << std::right << std::setw(16) << std::setfill(' ') << sum_total.n_doc_comments;
  std::cout << std::right << std::setw(16) << std::setfill(' ') << sum_total.n_blank;
  std::cout << std::right << std::setw(16) << std::setfill(' ') << sum_total.n_loc;
  std::cout << std::right << std::setw(18) << std::setfill(' ') << sum_total.n_lines;
  std::cout << "\n";
}

void print_result(std::vector<FileInfo>& db, LineCounter& sum_total) {
  std::cout << "Files processed: " << db.size() << "\n"
               "-----------------------------------------------------------------------------------"
               "-------------------------------\n"
               "Filename            Language      Comments        Doc Comments    Blank           "
               "Code            # of lines \n"
               "-----------------------------------------------------------------------------------"
               "-------------------------------\n";
  print_data(db);
  std::cout << "-----------------------------------------------------------------------------------"
               "-------------------------------\n";

  print_sum(db, sum_total);

  std::cout << "-----------------------------------------------------------------------------------"
               "-------------------------------\n";
}
