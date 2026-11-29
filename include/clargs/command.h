#pragma once

#include <string>

enum CommandType { FLAG, PARAM };

class Command {
public:
  Command() = delete;
  Command(std::string /* flag */, CommandType /* type */, bool /* required */);

  void SetParam(std::string param) { m_parameter = param; }

  std::string GetFlag() { return m_flag; }
  std::string GetParam() { return m_parameter; }
  bool Required() { return m_required; }
  bool Valid() { return m_valid; }

private:
  std::string m_flag;
  std::string m_parameter;
  CommandType m_type;
  bool m_required;
  bool m_valid;
};
