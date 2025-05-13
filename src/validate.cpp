#include <iomanip>
#include <iostream>
#include <optional>
#include <set>

#include "file_utils.hpp"
#include "sloc_definitions.hpp"
#include "sloc_utils.hpp"
#include "validate.hpp"


/**
 *
 * Checks if the given sorting option character is one of the valid options:
 * 'f', 't', 'c', 'd', 'b', 's', 'a'. If valid, sets the corresponding field
 * in the run_options structure.
 *
 * @param order_option A character representing the desired sorting option.
 * @param run_options Reference to the structure where options are stored.
 *
 * @throws std::invalid_argument If the provided option is not valid.
 */
void validate_order_option(char order_option, RunningOpt& run_options) {
  const std::set<char> valid_order_options{ 'f', 't', 'c', 'd', 'b', 's', 'a' };

  auto it = valid_order_options.find(order_option);
  if (it != valid_order_options.end()) {
    run_options.order_option = order_option;
  }

  else {
    throw std::invalid_argument(order_option + " is not a valid order option");
  }
}

/**
 * Checks for valid options like -h, --help, -r, -s, -S, and -f. Handles help display,
 * recursive mode, full path flag, and sorting options. Also processes files and directories,
 * adding valid entries to the input list.
 *
 * @param argv Array of command-line arguments.
 * @param argc Number of arguments.
 * @param run_options Reference to the structure that stores parsed options.
 *
 * @throws std::invalid_argument If arguments are missing, duplicated, or invalid.
 */
void validate_options(char* argv[], const int argc, RunningOpt& run_options) {
  std::vector<std::string> valid_options{ "-h", "--help", "-r", "-s", "-S", "-f" };
  bool skip_next{ false };

  for (int i = 1; i < argc; ++i) {
    if (skip_next) {
      skip_next = false;
      continue;
    }

    std::string current_arg{ argv[i] };

    if (argv[i] == valid_options[0] || argv[i] == valid_options[1]) {
      usage();
      exit(EXIT_SUCCESS);
    }

    else if (argv[i] == valid_options[2]) {
      run_options.is_recursive = true;
    }

    else if(argv[i] == valid_options[5]){
        run_options.show_full_path = true;
    }

    else if (argv[i] == valid_options[3] || argv[i] == valid_options[4]) {

      if (run_options.is_ascending
          || (!run_options.is_ascending && run_options.order_option != (char)0)) {
        throw std::invalid_argument("you can only use one sorting option (-s or -S).");
      }

      if (i + 1 >= argc) {
        throw std::invalid_argument("You need to put an order option");
      }

      run_options.is_ascending = (current_arg == valid_options[3]);

      std::string next_arg{ argv[i + 1] };

      if (next_arg.length() > 1) {
        throw std::invalid_argument("the order option must have one character");
      }

      validate_order_option(next_arg[0], run_options);
      skip_next = true;
    }

    else {
      char path_type{ getPathType(current_arg) };

      if (path_type == 'd') {
        int valid_files_number{ createFileList(
          current_arg, run_options.is_recursive, run_options.input_list) };

        if (valid_files_number <= 0) {
          throw std::invalid_argument("unable to find any supported source file inside directory " + current_arg);

        }
      } else if (path_type == 'f') {
        std::optional<std::string> extension{ getExtension(current_arg) };

        if (!extension.has_value() || getLangType(extension.value()) == lang_type_e::UNDEF) {
          throw std::invalid_argument(extension.value() + " files are not supported at this time.\n");
        }

        run_options.input_list.push_back(current_arg);
      } else {
        throw std::invalid_argument("unable to read " + current_arg);
      }
    }
  }
}

/**
 * Checks if at least one argument was provided. If so, delegates validation
 * to validate_options, allowing the arguments provided to be properly validaded.
 * If an argument is invalid, catches and reports any thrown exceptions.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @param run_options Reference to the structure that will hold the parsed options.
 */

void validate_arguments(int argc, char* argv[], RunningOpt& run_options) {
  try {
    std::vector<std::string> argvs;
    if (argc == 1) {
      throw std::invalid_argument("you need to provide at least one file or directory");
    }

    validate_options(argv, argc, run_options);

  } catch (const std::exception& e) {
    std::cerr << "Sorry, " << e.what() << "\n";
    exit(EXIT_FAILURE);
  }
}
