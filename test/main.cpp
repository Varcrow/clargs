#include <iostream>

#include "clargs/clargs.h"
#include "clargs/option.h"

int main(int argc, char* argv[]) {
  Clargs clargs;

  bool result = clargs.AddOption("query", "-q", "--query", true, OptionType::PARAM)
                    .AddOption("path", "-p", "--path", true, OptionType::PARAM)
                    .Parse(argc, argv);

  if (!result) {
    for (auto& error : clargs.GetErrors()) {
      switch (error.type) {
        case ParseErrorType::DuplicateArgument:
          std::cout << "clargs: duplicate argument " << error.flag << std::endl;
          break;
        case ParseErrorType::UnknownArgument:
          std::cout << "clargs: unknown argument " << error.flag << std::endl;
          break;
        case ParseErrorType::MissingRequired:
          std::cout << "clargs: missing argument " << error.flag << std::endl;
          break;
        case ParseErrorType::MissingValue:
          std::cout << "clargs: missing value for " << error.flag << std::endl;
          break;
      }
    }

    return 2;
  }

  if (auto query = clargs.GetOption("query")) {
    std::cout << "Following query was provided: " << query->param << std::endl;
  }

  if (auto path = clargs.GetOption("path")) {
    std::cout << "Following path was provided: " << path->param << std::endl;
  }

  return 0;
}
