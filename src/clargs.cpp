#include "clargs/clargs.h"
#include "clargs/command.h"
#include <sstream>
#include <string>

Clargs::Clargs() {}

Clargs &Clargs::AddCommand(Command *command) {
  m_commands.insert({command->GetFlag(), command});
  return *this;
}

void Clargs::Parse(int argc, char *argv[]) {
  std::string input{""};
  std::string cmd{""};
  std::string param{""};
  std::stringstream ss{};

  for (int i = 1; i < argc; i++) {
    input.append(argv[i]);
    if (i < (argc - 1))
      input.append(" ");
  }

  ss.str(input);

  while (!ss.eof()) {
    ss >> cmd;

    if (m_commands.find(cmd) == m_commands.end()) {
      continue;
    }

    if (m_commands[cmd]->GetType() == CommandType::FLAG) {
      m_commands[cmd]->SetValid();
      continue;
    }

    if (!ss.eof()) {
      ss >> param;
      m_commands[cmd]->SetParam(param);
      m_commands[cmd]->SetValid();
    }
  }
}
