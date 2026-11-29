#pragma once

#include <string>

enum ArgType { FLAG, PARAM };

class Arg {
public:
  Arg() = delete;
  Arg(std::string /* flag */, ArgType /* type */, bool /* required */);

  void SetParam(std::string param) { m_parameter = param; }
  void SetValid() { m_valid = true; }

  std::string GetFlag() { return m_flag; }
  std::string GetParam() { return m_parameter; }
  ArgType GetType() { return m_type; }
  bool Required() { return m_required; }
  bool Valid() { return m_valid; }

private:
  std::string m_flag;
  std::string m_parameter;
  ArgType m_type;
  bool m_required;
  bool m_valid;
};
