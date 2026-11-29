#include "clargs/clargs.h"
#include "clargs/command.h"
#include <iostream>

int main(int argc, char *argv[]) {
  Clargs clargs;

  Command query("-q", CommandType::PARAM, true);
  Command path("-p", CommandType::PARAM, true);

  clargs.AddCommand(&query).AddCommand(&path).Parse(argc, argv);

  if (query.Valid()) {
    std::cout << "Query param: " << query.GetParam() << std::endl;
  } else {
    std::cout << "Nothing provided for query." << std::endl;
  }

  if (path.Valid()) {
    std::cout << "Path param: " << path.GetParam() << std::endl;
  } else {
    std::cout << "Nothing provided for path." << std::endl;
  }

  return 0;
}
