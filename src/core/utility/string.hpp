#ifndef DRAGONFLY_UTILITY_STRING_HPP
#define DRAGONFLY_UTILITY_STRING_HPP

#include <format>
#include <ios>
#include <iostream>
#include <ostream>

#include "utility/time.hpp"

namespace df {

// Stream overload first so the no-stream overload can see it (templates are
// only declared at the point of definition unless forward-declared).
template <typename... Args>
std::size_t WriteMessage(std::ostream& stream, std::format_string<Args...> fmt,
                         Args&&... args) {
  const auto time = GetTimeString();
  const auto message = std::format(fmt, std::forward<Args>(args)...);
  stream.write(time.c_str(), static_cast<std::streamsize>(time.size()));
  stream.write(message.c_str(), static_cast<std::streamsize>(message.size()));
  return time.size() + message.size();
}

template <typename... Args>
void WriteMessage(std::format_string<Args...> fmt, Args&&... args) {
  WriteMessage(std::cerr, fmt, std::forward<Args>(args)...);
}
}  // namespace df
#endif  // DRAGONFLY_UTILITY_STRING_HPP
