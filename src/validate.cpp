#include <iomanip>
#include <iostream>
#include <optional>
#include <set>

#include "file_utils.hpp"
#include "sloc_definitions.hpp"
#include "sloc_utils.hpp"
#include "validate.hpp"

void validate_order_option(char order_option, RunningOpt& run_options) {
  const std::set<char> valid_order_options{ 'f', 't', 'c', 'd', 'b', 's', 'a' };

  auto it = valid_order_options.find(order_option);
  if (it != valid_order_options.end()) {
    run_options.orderOption = order_option;
  }

  else {
    throw std::invalid_argument(order_option + " is not a valid order option");
  }
}

void validate_options(char* argv[], const int argc, RunningOpt& run_options) {
  std::vector<std::string> valid_options{ "-h", "--help", "-r", "-s", "-S" };
  bool skip_next{ false };

  for (int i = 1; i < argc; ++i) {
    if (skip_next) {
      skip_next = false;
      continue;
    }

    std::string current_arg{ argv[i] };

    if (argv[i] == valid_options[0] || argv[i] == valid_options[1]) {
      usage();
      exit(0);
    }

    else if (argv[i] == valid_options[2]) {
      run_options.isRecursive = true;
    }

    else if (argv[i] == valid_options[3] || argv[i] == valid_options[4]) {

      if (run_options.isAscending
          || (!run_options.isAscending && run_options.orderOption != (char)0)) {
        throw std::invalid_argument("You can only use one sorting option (-s or -S).");
      }

      if (i + 1 >= argc) {
        throw std::invalid_argument("You need to put an order option");
      }

      run_options.isAscending = (current_arg == valid_options[3]);

      std::string next_arg{ argv[i + 1] };

      if (next_arg.length() > 1) {
        throw std::invalid_argument("The options only have one character");
      }

      validate_order_option(next_arg[0], run_options);
      skip_next = true;
    }

    else {
      char pathType{ getPathType(current_arg) };

      if (pathType == 'd') {
        int validFilesNumber{ createFileList(
          current_arg, run_options.isRecursive, run_options.input_list) };

        if (validFilesNumber <= 0) {
          std::cout << " Sorry, unable to find any supported source file inside directory "
                    << std::quoted(current_arg) << '\n';
          exit(EXIT_FAILURE);
        }
      } else if (pathType == 'f') {
        std::optional<std::string> extension{ getExtension(current_arg) };

        if (!extension.has_value() || getLangType(extension.value()) == lang_type_e::UNDEF) {
          std::cout << "Sorry, " << std::quoted(extension.value())
                    << " files are not supported at this time.\n";
          exit(EXIT_FAILURE);
        }

        run_options.input_list.push_back(current_arg);
      } else {
        std::cout << "Sorry, unable to read " << std::quoted(current_arg) << '\n';
        exit(EXIT_FAILURE);
      }
    }
  }
}

void validate_arguments(int argc, char* argv[], RunningOpt& run_options) {
  try {
    std::vector<std::string> argvs;
    if (argc == 1) {
      throw std::invalid_argument("Sorry, you need to provide at least one file");
    }

    validate_options(argv, argc, run_options);

  } catch (const std::exception& e) {
    std::cerr << "Sorry, an error occured: " << e.what() << "\n";
    exit(EXIT_FAILURE);
  }
}
