#pragma once

#include <string>

enum class ParseErrorType {
  UnknownArgument,
  DuplicateArgument,
  MissingValue,
  MissingRequired,
};

struct ParseError {
  ParseErrorType type;
  std::string flag;
};
