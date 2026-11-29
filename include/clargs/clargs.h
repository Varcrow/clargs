#pragma once

#include "clargs/arg.h"
#include <unordered_map>

class Clargs {
public:
  Clargs();

  Clargs &AddArg(Arg * /* arg */);
  [[nodiscard]] bool Parse(int /* argc */, char *[] /*argv*/);

  std::vector<std::string> GetErrors() { return m_errors; }

private:
  std::unordered_map<std::string, Arg *> m_arguements;
  std::vector<std::string> m_errors;
};
