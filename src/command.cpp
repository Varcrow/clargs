#include "clargs/command.h"

Command::Command(std::string flag, CommandType type, bool required)
    : m_flag(flag), m_parameter(""), m_type(type), m_required(required),
      m_valid(false) {}
