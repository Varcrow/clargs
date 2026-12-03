/// @file clargs.h
/// @brief Minimal command-line argument parser.

#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

#include "clargs/option.h"
#include "clargs/parse_error.h"

/// @brief Declares and parses command-line options.
///
/// Register options with RegisterOption(), call Parse() with the arguments
/// from main(), then read results with CollectFirstValue(),
/// CollectAllValues(), and IsValid(). If Parse() fails, GetErrors() describes
/// every problem found.
///
/// Options are identified in code by the unique @c name given at
/// registration, and on the command line by their short or long flag.
///
/// @code
/// Clargs clargs;
/// clargs
///   .RegisterOption("query", "-q", "--query", true, Arity::One)
///   .RegisterOption("files", "-f", "--files", false, Arity::Many);
///
/// if (!clargs.Parse(argc, argv)) {
///   for (const auto& err : clargs.GetErrors()) { /* report */ }
///   return 1;
/// }
///
/// std::string query = clargs.CollectFirstValue("query");
/// std::vector<std::string> files = clargs.CollectAllValues("files");
/// @endcode
///
/// @note Not thread-safe.
/// @note Passing an unregistered option name to any getter is a programmer
///       error: it asserts in debug builds and returns an empty result
///       (@c "", an empty vector, or @c false) in release builds.
/// @note If any errors are returned from Clargs::Parse() it's recommended to log them to user and
///       terminate the program since something stated as required is missing.
class Clargs {
 public:
  Clargs();

  /// @brief Registers an option to be recognized by Parse().
  ///
  /// Call this before Parse(). Registration problems are programmer errors
  /// and are caught by assertions in debug builds.
  ///
  /// @param name Unique identifier used to look the option up later.
  /// @param optionShort Short flag including the dash, e.g. "-q". May be
  ///        empty if @p optionLong is provided.
  /// @param optionLong Long flag including dashes, e.g. "--query". May be
  ///        empty if @p optionShort is provided.
  /// @param required Whether the option must appear on the command line.
  ///        Enforced by CheckRequiredOptions().
  /// @param arity How many values the option takes:
  ///        - Arity::One:  exactly one value (the next argument).
  ///        - Arity::Many: one or more values, consumed until the next
  ///          recognized flag or the end of the arguments.
  ///        Any other Arity value takes no values.
  /// @return This object, to allow chaining.
  ///
  /// @warning @p name, @p optionShort, and @p optionLong must each be unique
  ///          across all registered options, and at least one flag must be
  ///          non-empty. Violations assert in debug builds. In release builds
  ///          a duplicate @p name is ignored and the original is kept.
  ///
  /// @code
  /// clargs
  ///   .RegisterOption("query", "-q", "--query", true, Arity::One)
  ///   .RegisterOption("path", "-p", "--path", true, Arity::One);
  /// @endcode
  Clargs& RegisterOption(const std::string& name,
                         const std::string& optionShort,
                         const std::string& optionLong,
                         bool required,
                         Arity arity);

  /// @brief Parses command-line arguments against the registered options.
  ///
  /// Skips argv[0] and collects all errors rather than stopping at the
  /// first. Errors reported:
  /// - ParseErrorType::UnknownArgument:   a flag that matches no option.
  /// - ParseErrorType::MissingValue:      a value-taking option with no value.
  /// - ParseErrorType::DuplicateArgument: an option given more than once.
  ///   Values from the repeated occurrence are discarded; the first
  ///   occurrence's values are kept.
  ///
  /// @note Does not check for missing required options and does not clear
  ///       state from a previous call, so call it once per object.
  ///
  /// @param argc Argument count, as passed to main().
  /// @param argv Argument vector, as passed to main(). Must not be null.
  /// @return true if no errors were found; false otherwise, in which case
  ///         GetErrors() explains why.
  [[nodiscard]] bool Parse(int argc, char* argv[]);

  /// @brief Returns the errors found so far.
  /// @return Errors in the order encountered; empty if none were found or
  ///         Parse() hasn't been called. The reference is invalidated by
  ///         any later call that adds errors.
  [[nodiscard]] const std::vector<ParseError>& GetErrors() const {
    return m_errors;
  }

  /// @brief Returns the first value parsed for an option.
  /// @param name The name the option was registered under.
  /// @return The first value, or an empty string if the option had no values
  ///         (not given, or missing its value). An empty result is therefore
  ///         ambiguous with an explicitly passed empty string; use
  ///         IsValid() to tell whether the option was present.
  [[nodiscard]] std::string CollectFirstValue(const std::string& name);

  /// @brief Returns every value parsed for an option, in command-line order.
  /// @param name The name the option was registered under.
  /// @return All values; empty if the option had none.
  [[nodiscard]] std::vector<std::string> CollectAllValues(const std::string& name);

  /// @brief Reports whether an option was seen during Parse().
  ///
  /// @param name The name the option was registered under.
  /// @return true if the option appeared on the command line. This includes
  ///         an option that was given without its required value, since that
  ///         is reported as a MissingValue error rather than also as a
  ///         missing required option.
  [[nodiscard]] bool IsValid(const std::string& name);

 private:
  /// @brief Finds an option by its short or long flag.
  /// @param flag The flag as written on the command line, e.g. "-q".
  /// @return The matching option, or nullptr if no option uses that flag.
  /// @note Matches flags, not registered names. Use m_options.find() to
  ///       look up by name.
  Option* FindOption(const std::string& flag);

  /// @brief Appends a MissingRequired error for each required option that
  ///        was never seen.
  void CheckRequiredOptions();

  int m_id{0};  ///< Next unique id to hand out to a registered option.
  std::unordered_map<std::string, Option> m_options;  ///< Registered options, keyed by name.
  std::vector<ParseError> m_errors;                   ///< Errors found during parsing.

  /// Parallel to m_values: m_owners[i] is the id of the option that
  /// m_values[i] belongs to.
  std::vector<size_t> m_owners;
  std::vector<std::string> m_values;  ///< All parsed values, in command-line order.
};
