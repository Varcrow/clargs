#pragma once

#include <string>

enum class OptionType { FLAG, PARAM };

struct Option {
  std::string optionShort;
  std::string optionLong;
  std::string* param;
  OptionType type;
  bool required;
  bool valid;
};
