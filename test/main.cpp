#include <iostream>

#include "clargs/clargs.h"

int main(int argc, char* argv[]) {
  Clargs clargs;

  // Registering different types of options
  clargs
      .RegisterOption("query", "-q", "--query", true, Arity::One)   // Required single value option
      .RegisterOption("files", "-f", "--files", true, Arity::Many)  // Required multi value option
      .RegisterOption("verbose", "-v", "--verbose", false, Arity::Flag);  // Non-required flag option

  // Parsing and checking for errors
  // Note: It's recommended to read errors to users and terminate program since some
  //       requirement is missing
  if (!clargs.Parse(argc, argv)) {
    std::cout << "Error parsing arguments" << std::endl;
    std::cout << "Usage: -q [query] -f [files...] -v" << std::endl;
    return 1;
  }

  // Getting different values from options
  std::string query = clargs.CollectFirstValue("query"); // Collect a single value associated with name
  std::vector<std::string> files = clargs.CollectAllValues("files"); // Collect all values associated with name
  bool verbose = clargs.IsValid("verbose"); // Confirm if a flaf was passed

  // Using values
   
  std::cout << "Querying: " << query << std::endl;

  std::cout << "In files: ";
  for (auto& file : files) {
    std::cout << file << " ";
  }
  std::cout << std::endl;

  if(verbose) {
    std::cout << "In verbose mode" << std::endl;
  }

  return 0;
}
