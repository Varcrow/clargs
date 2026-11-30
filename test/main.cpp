#include <iostream>

#include "clargs/clargs.h"
#include "clargs/parse_error.h"

int main(int argc, char* argv[]) {
  Clargs clargs;

  Arg query("-q", ArgType::PARAM, true);
  Arg path("-p", ArgType::PARAM, true);
  Arg flag("-f", ArgType::FLAG, true);

  bool result = clargs.AddArg(&query).AddArg(&path).AddArg(&flag).Parse(argc, argv);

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
  }

  return 0;
}
