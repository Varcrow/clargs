#include "clargs/arg.h"

Arg::Arg(std::string flag, ArgType type, bool required)
    : m_flag(flag), m_parameter(""), m_type(type), m_required(required),
      m_valid(false) {}
