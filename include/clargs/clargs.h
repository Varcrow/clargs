/// @file clargs.h
/// @brief Minimal command-line argument parser.

#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "clargs/option.h"
#include "clargs/parse_error.h"

/// @brief Declares and parses command-line options.
///
/// Register options with AddOption(), call Parse() with the arguments
/// from main(), then read results with GetOption(). If Parse() fails,
/// GetErrors() describes every problem found.
///
/// @code
/// Clargs clargs;
/// clargs.AddOption("query", "-q", "--query", true, OptionType::PARAM);
///
/// if (!clargs.Parse(argc, argv)) {
///   for (const auto& err : clargs.GetErrors()) { /* report */ }
///   return 1;
/// }
/// const Option* query = clargs.GetOption("query");
/// @endcode
///
/// @note Not thread-safe.
class Clargs {
 public:
  Clargs();

  /// @brief Adds a new option to be parsed
  /// @param name Unique identifier used to look the option up later.
  /// @param optionShort The short form option including the dash, i.e. "-q".
  /// @param optionLong The long form option including dashes, i.e. "--query".
  /// @param required Whether Parse() fails if this option is absent.
  /// @param type FLAG (no value, presence only) or PARAM (takes a value).
  /// @param The amount of values expected for an option, -1 means any number
  /// @return This object, to allow chaining.
  /// @warning Adding an option with an existing name replaces it. // verify
  /// @code
  /// Clargs clargs;
  /// clargs
  ///   .AddOption("query", "-q", "--query", true, OptionType::PARAM)
  ///   .AddOption("path", "-p", "--path", true, OptionType::PARAM);
  /// @endcode
  Clargs& RegisterOption(const std::string& name,
                         const std::string& optionShort,
                         const std::string& optionLong,
                         bool required,
                         Arity arity);

  /// @brief Parses command-line arguments against the registered options.
  ///
  /// Clears any errors from a previous call, skips argv[0], and collects
  /// all errors rather than stopping at the first.
  ///
  /// @param argc Argument count, as passed to main().
  /// @param argv Argument vector, as passed to main().
  /// @return true if parsing succeeded with no errors; false otherwise,
  ///         in which case GetErrors() explains why.
  [[nodiscard]] bool Parse(int argc, char* argv[]);

  /// @brief Returns the errors found by the last Parse() call.
  /// @return Errors in the order encountered; empty if Parse() succeeded
  ///         or hasn't been called. Invalidated by the next Parse().
  [[nodiscard]] const std::vector<ParseError>& GetErrors() const {
    return m_errors;
  }

  [[nodiscard]] std::string CollectFirstValue(const std::string& name);
  [[nodiscard]] std::vector<std::string> CollectAllValues(const std::string& name);
  [[nodiscard]] bool IsValid(const std::string& name);

 private:
  /// Finds an option by its short or long flag; nullptr if unknown.
  Option* FindOption(const std::string& flag);

  /// Appends an error to m_errors for each required option never seen.
  void CheckRequiredOptions();

  std::vector<ParseError> m_errors;
  std::unordered_map<std::string, Option> m_options;

  // NEW STUFF
  int m_id;
  std::vector<size_t> m_owners;
  std::vector<std::string> m_values;
};
