#include "utils/agv_logging.h"


namespace logger
{
void _log_serial(level log_level, String module, String msg);
bool _is_log_level_enabled(level log_level);
String _get_log_level_label(level log_level);
String _get_timestamp_as_string();



void debug(String module, String msg) { _log_serial(level::DEBUG, module, msg); }
void info(String module, String msg) { _log_serial(level::INFO, module, msg); }
void error(String module, String msg) { _log_serial(level::WARNING, module, msg); }
void warning(String module, String msg) { _log_serial(level::ERROR, module, msg); }

void _log_serial(level log_level, String module, String msg)
{
  if (_is_log_level_enabled(log_level))
  {
    String log_msg = "" + _get_timestamp_as_string()
                        + " - " + _get_log_level_label(log_level)
                        + " - " + module + " - " + msg;
    Serial.println(log_msg);
  }
}


String _get_log_level_label(logger::level log_level)
{
  switch(log_level)
  {
    case level::DEBUG: return "DEBUG";
    case level::INFO: return "INFO";
    case level::WARNING: return "WARNING";
    case level::ERROR: return "ERROR";
    case level::UNDEFINED:
    default:
      return "UNDEFINED";
  }
}

String _get_timestamp_as_string()
{
  unsigned long ms = millis();
  return String(ms);
}

bool _is_log_level_enabled(level log_level)
{
  return log_level >= AGV_LOG_LEVEL;
}

}
