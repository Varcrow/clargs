#pragma once

#include <unordered_map>

#include "clargs/arg.h"
#include "clargs/option.h"
#include "clargs/parse_error.h"

class Clargs {
 public:
  Clargs();

  Clargs& AddArg(Arg* /* arg */);
  [[nodiscard]] bool Parse(int /* argc */, char*[] /*argv*/);

  std::vector<ParseError> GetErrors() {
    return m_errors;
  }

  // NEW
  Clargs& AddOption(std::string name,
                    std::string optionShort,
                    std::string optionLong,
                    bool required,
                    OptionType type);

 private:
  std::unordered_map<std::string, Arg*> m_arguments;
  std::vector<ParseError> m_errors;

  // NEW
  std::unordered_map<std::string, Option> m_options;
};
