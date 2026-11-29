#pragma once

#include "clargs/command.h"
#include <vector>

class Clargs {
public:
  Clargs();

  Clargs &AddCommand(Command &command);
  void Parse(int /* argc */, char** /*argv[]*/);

private:
  std::vector<Command *> m_commands;
};
