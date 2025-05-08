#ifndef RUNNING_OPT_HPP
#define RUNNING_OPT_HPP
#include <vector>
#include <string>

struct RunningOpt {
    std::vector<std::string> input_list;  //!< This might be a list of filenames or a directories.
    bool isRecursive{ false };
    bool isAscending{ false };
    char orderOption = (char)0;
  };
  
#endif