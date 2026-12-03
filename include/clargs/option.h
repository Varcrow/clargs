/// @file option.h
/// @brief Types describing a single command-line option.

#pragma once

#include <string>

/// @brief The different amounts a value can recieve
///
/// 
enum class Arity { Flag, One, Many };

/// @brief A registered command-line option and its parse state.
///
/// Created by Clargs::AddOption() and updated by Clargs::Parse().
struct Option {
  /// The id that Clargs will assign and use to collect associated values
  int id;

  /// Short form including the dash, e.g. "-q".
  std::string optionShort;

  /// Long form including the dashes, e.g. "--query".
  std::string optionLong;

  /// The amount of values to be parsed
  Arity arity;

  /// Whether Parse() reports an error if this option is absent.
  bool required;

  /// Set by Parse(): true if the option was seen on the command line and,
  /// for PARAM options, had a value. // verify
  bool valid;
};
