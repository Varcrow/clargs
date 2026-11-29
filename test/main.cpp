#include "clargs/clargs.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  Clargs clargs;
  std::string input{""};
  std::vector<std::string> cmds{};
  std::vector<std::string> args{};
  std::stringstream ss{};

  for (int i = 1; i < argc; i++) {
    input.append(argv[i]);
    if (i < (argc - 1))
      input.append(" ");
  }

  ss.str(input);

  while (!ss.eof()) {
    std::string cmd{""};
    std::string arg{""};

    ss >> cmd;
    cmds.push_back(cmd);

    if (!ss.eof()) {
      ss >> arg;
      args.push_back(arg);
    }
  }

  std::cout << "Cmds: ";
  for (auto& cmd : cmds) {
    std::cout << cmd << " ";
  }
  std::cout << std::endl;

  std::cout << "Args: ";
  for (auto& arg : args) {
    std::cout << arg << " ";
  }
  std::cout << std::endl;

  return 0;
}
