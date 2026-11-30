#include "clargs/clargs.h"

#include <string>
#include <utility>

#include "clargs/arg.h"
#include "clargs/parse_error.h"

Clargs::Clargs() {}

Clargs& Clargs::AddArg(Arg* arg) {
  // Maybe assert here that if programmer tries to add duplicate Arg
  m_arguments.insert({arg->GetFlag(), arg});
  return *this;
}

bool Clargs::Parse(int argc, char* argv[]) {
  m_errors.clear();

  // Start at index 1 to avoid program arg
  for (int i = 1; i < argc; i++) {
    std::string flag{argv[i]};
    std::string param{};
    Arg* arg{};

    // Make sure arg exist
    auto it{m_arguments.find(flag)};
    if (it == m_arguments.end()) {
      m_errors.push_back({ParseErrorType::UnknownArgument, flag});
      continue;
    }

    arg = it->second;
    const bool takesValue = arg->GetType() != ArgType::FLAG;

    // If Arg requires parameter then we'll consume the next command line arg
    // here
    if (takesValue) {
      if (i + 1 >= argc || m_arguments.count(argv[i + 1])) {
        m_errors.push_back({ParseErrorType::MissingValue, flag});
        continue;
      }
      param = argv[++i];
    }

    // If Arg is already validated then this would be a duplicate
    if (arg->Valid()) {
      m_errors.push_back({ParseErrorType::DuplicateArgument, flag});
      continue;
    }

    // Set param
    if (takesValue)
      arg->SetParam(param);

    // Finally set valid
    arg->SetValid();
  }

  // Checks for args that were required but not valid after parse
  for (auto& [flag, arg] : m_arguments) {
    if (arg->Required() && !arg->Valid())
      m_errors.push_back({ParseErrorType::MissingRequired, flag});
  }

  return m_errors.empty();
}

bool Clargs::Parse(int argc, char* argv[]) {
  m_errors.clear();

  // Start at index 1 to avoid program arg
  for (int i = 1; i < argc; i++) {
    std::string flag{argv[i]};
    std::string param{};
    Arg* arg{};

    // Make sure arg exist
    auto it{m_arguments.find(flag)};
    if (it == m_arguments.end()) {
      m_errors.push_back({ParseErrorType::UnknownArgument, flag});
      continue;
    }

    arg = it->second;
    const bool takesValue = arg->GetType() != ArgType::FLAG;

    // If Arg requires parameter then we'll consume the next command line arg
    // here
    if (takesValue) {
      if (i + 1 >= argc || m_arguments.count(argv[i + 1])) {
        m_errors.push_back({ParseErrorType::MissingValue, flag});
        continue;
      }
      param = argv[++i];
    }

    // If Arg is already validated then this would be a duplicate
    if (arg->Valid()) {
      m_errors.push_back({ParseErrorType::DuplicateArgument, flag});
      continue;
    }

    // Set param
    if (takesValue)
      arg->SetParam(param);

    // Finally set valid
    arg->SetValid();
  }

  // Checks for args that were required but not valid after parse
  for (auto& [flag, arg] : m_arguments) {
    if (arg->Required() && !arg->Valid())
      m_errors.push_back({ParseErrorType::MissingRequired, flag});
  }

  return m_errors.empty();
}

Clargs& Clargs::AddOption(std::string name,
                          std::string optionShort,
                          std::string optionLong,
                          bool required,
                          OptionType type) {

  m_options.try_emplace(std::move(name),
                        Option{
                            .optionShort{std::move(optionShort)},
                            .optionLong{std::move(optionLong)},
                            .param{},
                            .type = type,
                            .required = required,
                            .valid = false,
                        });

  return *this;
}
