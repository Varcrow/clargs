#pragma once

#include <unordered_map>

#include "clargs/option.h"
#include "clargs/parse_error.h"

class Clargs {
 public:
  Clargs();

  Clargs& AddOption(std::string name,
                    std::string optionShort,
                    std::string optionLong,
                    bool required,
                    OptionType type);
  [[nodiscard]] bool Parse(int argc, char* argv[]);

  std::vector<ParseError> GetErrors() {
    return m_errors;
  }
  const Option* GetOption(const std::string& name) const;

 private:
  Option* FindOption(const std::string& flag);
  void GetMissingOptionErrors();

  std::vector<ParseError> m_errors;
  std::unordered_map<std::string, Option> m_options;
};
