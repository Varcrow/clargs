/// @file parse_error.h
/// @brief Types describing problems found while parsing arguments.

#pragma once

#include <string>

/// @brief The kind of problem Clargs::Parse() encountered.
enum class ParseErrorType {
  UnknownArgument,    ///< An argument matched no registered option.
  DuplicateArgument,  ///< The same option was supplied more than once.
  MissingValue,       ///< A PARAM option was given without a value.
  MissingRequired,    ///< A required option never appeared.
};

/// @brief A single problem found by Clargs::Parse().
///
/// Retrieve the full list with Clargs::GetErrors().
struct ParseError {
  /// What went wrong.
  ParseErrorType type;

  /// The offending argument exactly as typed (e.g. "-q" or "--bogus"), or,
  /// for MissingRequired, the option's long form. // verify
  std::string flag;
};
