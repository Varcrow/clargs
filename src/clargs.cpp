#include "clargs/clargs.h"

#include <string>
#include <utility>

#include "clargs/option.h"
#include "clargs/parse_error.h"

Clargs::Clargs() {}

Clargs& Clargs::AddOption(std::string name,
                          std::string optionShort,
                          std::string optionLong,
                          bool required,
                          OptionType type) {
  m_options.try_emplace(std::move(name),
                        Option{
                            .optionShort{std::move(optionShort)},
                            .optionLong{std::move(optionLong)},
                            .param{""},
                            .type = type,
                            .required = required,
                            .valid = false,
                        });
  return *this;
}

bool Clargs::Parse(int argc, char* argv[]) {
  m_errors.clear();

  // Start at index 1 to avoid program arg
  for (int i = 1; i < argc; i++) {
    std::string flag{argv[i]};
    std::string param{};
    Option* opt{FindOption(flag)};

    // If opt is nullptr flag is unknown
    if (!opt) {
      m_errors.push_back({ParseErrorType::UnknownArgument, flag});
      continue;
    }

    // Check if this option takes a param
    bool takesValue = opt->type != OptionType::FLAG;

    // If opt requires parameter then we'll consume the next command line arg here
    // but not set it just in case this is a duplicate option
    // FindOption is checked to make sure next argument isn't an option
    if (takesValue) {
      if (i + 1 >= argc || FindOption(argv[i + 1])) {
        opt->valid = true;  // This is technically not valid but setting this here removes error
                            // redudency from GetMissionOptionErrors()
        m_errors.push_back({ParseErrorType::MissingValue, flag});
        continue;
      }
      param = argv[++i];
    }

    // If opt is already valid then this would be a duplicate
    if (opt->valid) {
      m_errors.push_back({ParseErrorType::DuplicateArgument, flag});
      continue;
    }

    // Set opt param
    if (takesValue)
      opt->param = param;

    // Finally, everything was gud; set opt as valid
    opt->valid = true;
  }

  GetMissingOptionErrors();

  return m_errors.empty();
}

const Option* Clargs::GetOption(const std::string& name) const {
  auto it = m_options.find(name);
  return it != m_options.end() ? &it->second : nullptr;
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
void Clargs::GetMissingOptionErrors() {
  for (auto& [name, option] : m_options) {
    if (option.required == true && option.valid == false) {
      m_errors.push_back({ParseErrorType::MissingRequired, option.optionShort});
    }
  }
}
