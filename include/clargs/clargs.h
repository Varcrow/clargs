#pragma once

#include "clargs/arg.h"
#include "clargs/parse_error.h"
#include <unordered_map>

class Clargs {
public:
  Clargs();

  Clargs &AddArg(Arg * /* arg */);
  [[nodiscard]] bool Parse(int /* argc */, char *[] /*argv*/);

  std::vector<ParseError> GetErrors() { return m_errors; }

private:
  std::unordered_map<std::string, Arg *> m_arguments;
  std::vector<ParseError> m_errors;
};
