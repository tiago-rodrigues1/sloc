#include "validate.hpp"
#include <algorithm>
#include <iostream> 
#include "usage.hpp"
#include <set>


void validate_order_option(char order_option, RunningOpt& run_options) {
  const std::set<char> valid_order_options{ 'f', 't', 'c', 'd', 'b', 's', 'a' };

  auto it = std::find(std::begin(valid_order_options), std::end(valid_order_options), order_option);
  if (it != std::end(valid_order_options)) {
    run_options.orderOption = order_option;
  }

  else {
    throw std::invalid_argument(order_option + " is not a valid order option");
  }
}

void validate_options(char* argv[], const int argc, RunningOpt& run_options) {
  std::vector<std::string> valid_options{ "-h", "--help", "-r", "-s", "-S" };
  bool skip_next{ false };

  for (int i = 0; i < argc; ++i) {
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
