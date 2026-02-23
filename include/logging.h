// Copyright 2022 HX. All Rights Reserved.
// Author:  Zilong Zhao (zilong.zhao@rhino.auto)

#pragma once

#include <iostream>

inline std::string getLastFilenameFromFilePath(const std::string& filePath) {
  size_t lastSlashIndex = filePath.find_last_of("\\/");
  if (lastSlashIndex != std::string::npos) {
    return filePath.substr(lastSlashIndex + 1);
  }
  return filePath;
}

inline std::string getSecondLastFilenameFromFilePath(
    const std::string& filePath) {
  size_t lastSlashIndex = filePath.find_last_of("\\/");
  if (lastSlashIndex != std::string::npos) {
    size_t secondLastSlashIndex =
        filePath.find_last_of("\\/", lastSlashIndex - 1);
    if (secondLastSlashIndex != std::string::npos) {
      return filePath.substr(secondLastSlashIndex + 1);
    }
  }
  return filePath;
}

enum class LogLevel { DEBUG, INFO, WARN, ERROR, FATAL };

#if BRIEF_LOG
inline LogLevel currentLogLevel = LogLevel::INFO;
#else
inline LogLevel currentLogLevel = LogLevel::DEBUG;
#endif
// extern LogLevel currentLogLevel;

// ANSI颜色转义码
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

#define VLEVEL_TEMPLATE(level, ...)                                            \
  do {                                                                         \
    if (LogLevel::level >= currentLogLevel) {                                  \
      std::string level_color;                                                 \
      std::string keyword_color;                                               \
      if (LogLevel::level == LogLevel::DEBUG) {                                \
        level_color = ANSI_COLOR_GREEN;                                        \
      } else if (LogLevel::level == LogLevel::INFO) {                          \
        level_color = ANSI_COLOR_CYAN;                                         \
      } else if (LogLevel::level == LogLevel::WARN) {                          \
        level_color = ANSI_COLOR_YELLOW;                                       \
      } else if (LogLevel::level == LogLevel::ERROR ||                         \
                 LogLevel::level == LogLevel::FATAL) {                         \
        level_color = ANSI_COLOR_RED;                                          \
        keyword_color = ANSI_COLOR_MAGENTA;                                    \
      }                                                                        \
      std::cerr << level_color << "[" << #level << "] "                        \
                << getLastFilenameFromFilePath(__FILE__) << ":" << __LINE__    \
                << ": " << __FUNCTION__ << ": " << keyword_color       \
                << __VA_ARGS__ << ANSI_COLOR_RESET    \
                << std::endl;                                                  \
    }                                                                          \
  } while (false)

// #define VLEVEL_TEMPLATE(level, ...)                                           \
//   do {                                                                        \
//     if (LogLevel::level >= currentLogLevel) {                                 \
//       std::cerr << "[" << #level << "] " << getLastFilenameFromFilePath(__FILE__) \
//                 << ":" << __LINE__ << ": " << __FUNCTION__ << ": " << __VA_ARGS__ << std::endl;        \
//     }                                                                         \
//   } while (false)

#define VDEBUG(...) VLEVEL_TEMPLATE(DEBUG, __VA_ARGS__)
#define VINFO(...) VLEVEL_TEMPLATE(INFO, __VA_ARGS__)
#define VWARN(...) VLEVEL_TEMPLATE(WARN, __VA_ARGS__)
#define VERROR(...) VLEVEL_TEMPLATE(ERROR, __VA_ARGS__)
#define VFATAL(...) VLEVEL_TEMPLATE(FATAL, __VA_ARGS__)
