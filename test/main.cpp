#include <iostream>

#include "clargs/clargs.h"
#include "clargs/option.h"

int main(int argc, char* argv[]) {
  Clargs clargs;

  bool result = clargs.RegisterOption("query", "-q", "--query", true, Arity::Many)
                    .RegisterOption("path", "-p", "--path", true, Arity::One)
                    .RegisterOption("flag", "-f", "--flag", true, Arity::Flag)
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

  auto queries = clargs.CollectAllValues("query");
  auto path = clargs.CollectFirstValue("path");
  auto flag = clargs.IsValid("flag");

  std::cout << "Queries: ";
  for (auto& query : queries) {
    std::cout << query << " ";
  }
  std::cout << std::endl;

  std::cout << "Path: " << path << std::endl;

  if (flag) {
    std::cout << "Flag was passed" << std::endl;
  } else {
    std::cout << "Flag was not passed" << std::endl;
  }

  return 0;
}
