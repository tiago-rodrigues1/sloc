#include "sorting.hpp"
#include <algorithm>

bool compare(const char& orderOption, const FileInfo& a, const FileInfo& b) {
    switch (orderOption) {
    case 'c':
      return a.n_comments < b.n_comments;
      break;
    case 'b':
      return a.n_blank < b.n_blank;
      break;
    case 'a':
      return a.n_lines < b.n_lines;
      break;
    case 's':
      return a.n_loc < b.n_loc;
      break;
    case 'f':
      return a.filename[0] < b.filename[0];
      break;
    case 't':
      return a.type < b.type;
      break;
    case 'd':
      return a.n_doc_comments < b.n_doc_comments;
      break;
    default:
      return false;
      break;
    }
  }
  
  void sort_files(std::vector<FileInfo>& file_infos, RunningOpt& run_options) {
  
    if (run_options.orderOption != (char)0) {
  
      std::sort(
        file_infos.begin(), file_infos.end(), [&run_options](const FileInfo& a, const FileInfo& b) {
          return compare(run_options.orderOption, a, b);
        });
  
      if (!run_options.isAscending) {
        std::reverse(file_infos.begin(), file_infos.end());
      }
    }
  }
  