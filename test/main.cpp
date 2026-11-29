#include "clargs/clargs.h"
#include "clargs/arg.h"
#include <iostream>

int main(int argc, char *argv[]) {
  Clargs clargs;

  Arg query("-q", ArgType::PARAM, true);
  Arg path("-p", ArgType::PARAM, true);
  Arg flag("-f", ArgType::FLAG, true);

  bool result = clargs.AddArg(&query).AddArg(&path).AddArg(&flag).Parse(argc, argv);

  if (!result) {
    for (auto& error : clargs.GetErrors()) {
      std::cout << error << std::endl;
    }
  }

  return 0;
}
