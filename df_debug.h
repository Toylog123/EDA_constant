#pragma once

#include <stdlib.h>
#include <iostream>
#include <string>

#define CONCAT_NAME_IMPL(arg1, arg2) arg1##arg2
#define CONCAT_NAME(arg1, arg2) CONCAT_NAME_IMPL(arg1, arg2)
/// @brief 匿名变量
#define ANONYMOUS_VAR(objName) CONCAT_NAME(objName, __COUNTER__)

/// @brief  源代码位置
struct SourceLoc {
  const char* filename;
  const char* funcname;
  uint32_t line;

  static SourceLoc Current(const char* fileName = __builtin_FILE(),
                           const char* funcName = __builtin_FUNCTION(),
                           uint32_t line = __builtin_LINE()) {
    return SourceLoc{fileName, funcName, line};
  }
};

/// @brief  颜色类，用于控制台输出
struct Color {
  enum Value {
    Green,
    Blue,
    Yellow,
    Red,
    Cyan,
    Magenta,
    White,
    Black,
    Reset,
    Count
  };

  static constexpr const char* Text[Count] = {
      "\033[32m",  // Green
      "\033[34m",  // Blue
      "\033[33m",  // Yellow
      "\033[31m",  // Red
      "\033[36m",  // Cyan
      "\033[35m",  // Magenta
      "\033[37m",  // White
      "\033[30m",  // Black
      "\033[0m"    // Reset
  };
};

// 重载 << 用于直接输出颜色码
inline std::ostream& operator<<(std::ostream& os, Color::Value c) {
  return os << Color::Text[c];
}

// 可变参数打印函数：带颜色
template <typename... Args>
void df_print(std::ostream& os, Color::Value color, Args&&... args) {
  std::cout << color;                              // 设置颜色
  ((std::cout << std::forward<Args>(args)), ...);  // C++17 折叠表达式
}

/// @brief 日志级别，用于日志分级
enum class LogLevel { Trace, Debug, Warn, Error, Fatal };

/// @brief 日志器
class Logger {
 public:
  static Logger& Instance() {
    static Logger s_inst;
    return s_inst;
  }

  template <typename... Args>
  void trace(Args&&... args) {
    log(LogLevel::Trace, std::forward<Args>(args)...);
  }

  template <typename... Args>
  void debug(Args&&... args) {
    log(LogLevel::Debug, std::forward<Args>(args)...);
  }

  template <typename... Args>
  void warn(Args&&... args) {
    log(LogLevel::Warn, std::forward<Args>(args)...);
  }
  template <typename... Args>
  void error(Args&&... args) {
    log(LogLevel::Error, std::forward<Args>(args)...);
  }

  template <typename... Args>
  void fatal(Args&&... args) {
    log(LogLevel::Fatal, std::forward<Args>(args)...);
  }

  void setLevel(LogLevel level) { m_level = level; }

  LogLevel level() const { return m_level; }

 private:
  Color::Value getColor() {
    auto levelV = static_cast<std::underlying_type_t<LogLevel>>(m_level);
    return static_cast<Color::Value>(levelV);
  }

  template <typename... Args>
  void log(LogLevel level, Args&&... args) {
    if (level < m_level)
      return;
    auto color = getColor();
    df_print(std::cout, color, std::forward<Args>(args)...);
    std::cout << Color::Reset << "\n" << std::flush;
  }

  Logger() : m_level(LogLevel::Trace) {}

 private:
  LogLevel m_level;
};

struct _LoggerInit {
  _LoggerInit(LogLevel level) { Logger::Instance().setLevel(level); }
};

#define DF_SET_GLOG_LEVEL(level) _LoggerInit ANONYMOUS_VAR(_logger_init)(level);

namespace df {
auto& glog = Logger::Instance();
}