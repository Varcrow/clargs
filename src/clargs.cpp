#include "clargs/clargs.h"
#include <cassert>
#include <sstream>
#include <string>

Clargs::Clargs() {}

Clargs &Clargs::AddArg(Arg *arg) {
  // Maybe assert here that if programmer tries to add duplicate Arg
  m_arguements.insert({arg->GetFlag(), arg});
  return *this;
}

bool Clargs::Parse(int argc, char *argv[]) {
  std::string input{""};
  std::string flag{""};
  std::string param{""};
  std::stringstream ss{};

  for (int i = 1; i < argc; i++) {
    input.append(argv[i]);
    if (i < (argc - 1))
      input.append(" ");
  }

  ss.str(input);

  while (!ss.eof()) {
    ss >> flag;

    // This would mean an invalid command line arg is passed.
    if (m_arguements.find(flag) == m_arguements.end()) {
      std::string error = "Error: unexpected arguement " + flag;
      m_errors.push_back(error);
      continue;
    }

    Arg *arg = m_arguements[flag];

    // If Arg is already valid then a duplicate command line arg is being passed
    // so continue
    if (arg->Valid()) {
      std::string error = "Error: duplicate arguement passed " + flag;
      m_errors.push_back(error);
      continue;
    }

    // Arg is flag and doesn't need param so validate and don't consume next
    // command line arg
    if (arg->GetType() == ArgType::FLAG) {
      arg->SetValid();
      continue;
    }

    // Arg was expected a parameter but hit eof command line args
    if (ss.eof()) {
      std::string error = "Error: expected value for arguement " + flag;
      m_errors.push_back(error);
      continue;
    }

    // Extract param and set Arg as valid
    ss >> param;
    arg->SetParam(param);
    arg->SetValid();
  }

  // Final check for missing arguments that are required but not valid after parse
  for (auto &[flag, arg] : m_arguements) {
    if (arg->Required() && !arg->Valid()) {
      std::string error = "Error: missing arguement " + flag;
      m_errors.push_back(error);
    }
  }

  return m_errors.empty();
}
