#pragma once

#include "clargs/command.h"
#include <unordered_map>

class Clargs {
public:
  Clargs();

  Clargs &AddCommand(Command * /* command */);
  void Parse(int /* argc */, char *[] /*argv*/);

private:
  std::unordered_map<std::string, Command*> m_commands;
};
