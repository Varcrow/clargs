/// @file option.h
/// @brief Types describing a single command-line option.

#pragma once

#include <string>

/// @brief The kind of command-line option.
enum class OptionType {
  FLAG,   ///< Takes no value; only its presence matters (e.g. "-v").
  PARAM   ///< Takes a value (e.g. "-q term" or "--query term").
};

/// @brief A registered command-line option and its parse state.
///
/// Created by Clargs::AddOption() and updated by Clargs::Parse().
/// Read it afterwards via Clargs::GetOption().
struct Option {
  /// Short form including the dash, e.g. "-q".
  std::string optionShort;

  /// Long form including the dashes, e.g. "--query".
  std::string optionLong;

  /// Value supplied on the command line. Empty for FLAG options, and for
  /// PARAM options that were not provided.
  std::string param;

  /// Whether this option takes a value.
  OptionType type;

  /// Whether Parse() reports an error if this option is absent.
  bool required;

  /// Set by Parse(): true if the option was seen on the command line and,
  /// for PARAM options, had a value. // verify
  bool valid;
};
