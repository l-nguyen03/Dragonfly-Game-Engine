#ifndef DRAGONFLY_LOG_MANAGER_HPP
#define DRAGONFLY_LOG_MANAGER_HPP

#include <cstdint>
#include <expected>
#include <filesystem>
#include <format>
#include <fstream>

#include "managers/manager.hpp"
#include "utility/singleton.hpp"
#include "utility/string.hpp"

namespace df {

class LogManager : public Manager, public Singleton<LogManager> {
 public:
  static constexpr std::string_view kDefaultLogFileName = "dragonfly.log";

  enum class LogLevel : uint8_t { Trace, Debug, Info, Warn, Error, Fatal };

  ~LogManager() override = default;

  LogManager& SetFlush(bool do_flush) {
    flush_after_each_write_ = do_flush;
    return *this;
  };

  LogManager& SetLogLevel(LogLevel log_level) {
    log_level_ = log_level;
    return *this;
  };

  LogManager& SetOutFile(std::string_view file_name) {
    out_ = std::ofstream(std::string{file_name});
    return *this;
  };

  template <typename... Args>
  std::expected<std::size_t, std::string_view> WriteLog(
      LogLevel level, std::format_string<Args...> fmt, Args&&... args) {
    if (level >= log_level_) {
      if (out_.is_open()) {
        auto byte_written =
            WriteMessage(out_, fmt, std::forward<Args>(args)...);
        if (flush_after_each_write_) {
          out_.flush();
        }
        return byte_written;
      }
      return std::unexpected("File is closed");
    }
    return 0;
  };

 protected:
 private:
  friend Singleton<LogManager>;
  LogManager() : Manager("LogManager") {};

  std::expected<void, std::string_view> StartUpImpl() override {
    return WriteLog(LogLevel::Info, "LogManager started")
        .transform([]([[maybe_unused]] std::size_t byte_written) -> void {});
  };

  std::expected<void, std::string_view> ShutDownImpl() override {
    return WriteLog(LogLevel::Info, "LogManager shut down")
        .transform([]([[maybe_unused]] std::size_t byte_written) -> void {});
  };

  std::ofstream out_{std::filesystem::path(kDefaultLogFileName)};
  LogLevel log_level_{LogLevel::Info};
  bool flush_after_each_write_{false};
};

}  // namespace df
#endif  // DRAGONFLY_LOG_MANAGER_HPP
