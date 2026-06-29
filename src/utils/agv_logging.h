#ifndef __AGV_LOGGING_H
#define __AGV_LOGGING_H

#ifndef AGV_LOG_LEVEL
#define AGV_LOG_LEVEL logger::level::INFO
#endif

#include <Arduino.h>

namespace logger
{

  enum level
  {
    UNDEFINED = -1,
    DEBUG = 0,
    INFO,
    WARNING,
    ERROR
  };

  void debug  (String module, String msg);
  void info   (String module, String msg);
  void warning(String module, String msg);
  void error  (String module, String msg);
}

#endif
