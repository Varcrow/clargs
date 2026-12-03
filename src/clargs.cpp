#include "clargs/clargs.h"

#include <cassert>

#include "clargs/option.h"
#include "clargs/parse_error.h"

Clargs::Clargs() {}

Clargs& Clargs::RegisterOption(const std::string& name,
                               const std::string& optionShort,
                               const std::string& optionLong,
                               bool required,
                               Arity arity) {
  // Programmer errors: catch them in debug builds
  assert(m_options.find(name) == m_options.end() && "RegisterOption: name already registered");
  assert((!optionShort.empty() || !optionLong.empty()) &&
         "RegisterOption: needs a short or long flag");
  assert((optionShort.empty() || !FindOption(optionShort)) &&
         "RegisterOption: short flag already in use");
  assert((optionLong.empty() || !FindOption(optionLong)) &&
         "RegisterOption: long flag already in use");

  // Release-build fallback: ignore the duplicate instead of overwriting or wasting an id
  if (m_options.find(name) != m_options.end())
    return *this;

  m_options.try_emplace(name, Option{m_id++, optionShort, optionLong, arity, required, false});
  return *this;
}

bool Clargs::Parse(int argc, char* argv[]) {
  for (int i = 1; i < argc; i++) {
    std::string flag{argv[i]};
    Option* opt{FindOption(flag)};

    if (!opt) {
      m_errors.push_back({ParseErrorType::UnknownArgument, flag});
      continue;
    }

    // Gather this occurrence's values locally; only commit them if it isn't a duplicate
    std::vector<std::string> values;
    const bool needsValue = opt->arity == Arity::One || opt->arity == Arity::Many;

    if (opt->arity == Arity::One) {
      if (i + 1 < argc && !FindOption(argv[i + 1]))
        values.push_back(argv[++i]);
    } else if (opt->arity == Arity::Many) {
      while (i + 1 < argc && !FindOption(argv[i + 1]))
        values.push_back(argv[++i]);
    }

    if (needsValue && values.empty()) {
      opt->valid = true;  // Technically not valid, but this prevents a redundant
                          // MissingRequired error from CheckRequiredOptions()
      m_errors.push_back({ParseErrorType::MissingValue, flag});
      continue;
    }

    // Already seen: report it and drop these values (they were still consumed above,
    // so they won't be misparsed as flags)
    if (opt->valid) {
      m_errors.push_back({ParseErrorType::DuplicateArgument, flag});
      continue;
    }

    // Everything checks out: commit values and mark valid
    for (auto& v : values) {
      m_values.push_back(std::move(v));
      m_owners.push_back(opt->id);
    }
    opt->valid = true;
  }

  CheckRequiredOptions();
  
  return m_errors.empty();
}

std::string Clargs::CollectFirstValue(const std::string& name) {
  auto it = m_options.find(name);
  assert(it != m_options.end() && "CollectFirstValue: unregistered option name");
  if (it == m_options.end())
    return "";

  for (size_t i = 0; i < m_owners.size(); i++) {
    if (m_owners[i] == it->second.id)
      return m_values[i];
  }
  return "";
}

std::vector<std::string> Clargs::CollectAllValues(const std::string& name) {
  std::vector<std::string> values;

  auto it = m_options.find(name);
  assert(it != m_options.end() && "CollectAllValues: unregistered option name");
  if (it == m_options.end())
    return values;

  for (size_t i = 0; i < m_owners.size(); i++) {
    if (m_owners[i] == it->second.id)
      values.push_back(m_values[i]);
  }
  return values;
}

bool Clargs::IsValid(const std::string& name) {
  // Was FindOption(name), which matches flags, not registered names
  auto it = m_options.find(name);
  assert(it != m_options.end() && "IsValid: unregistered option name");
  if (it == m_options.end())
    return false;

  return it->second.valid;
}

Option* Clargs::FindOption(const std::string& flag) {
  for (auto& [name, option] : m_options) {
    if ((!option.optionShort.empty() && option.optionShort == flag) ||
        (!option.optionLong.empty() && option.optionLong == flag))
      return &option;
  }
  return nullptr;
}

// Gets errors for all options that were required and never passed
void Clargs::CheckRequiredOptions() {
  for (auto& [name, option] : m_options) {
    if (option.required && !option.valid) {
      m_errors.push_back({ParseErrorType::MissingRequired, option.optionShort});
    }
  }
}
