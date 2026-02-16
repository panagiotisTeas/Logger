#ifndef LOGGER_H
#define LOGGER_H

#include <stdint.h>

typedef enum LogLevel
{
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
} LogLevel;

typedef enum LogOutput
{
    LOG_OUTPUT_CONSOLE  = (1 << 0),
    LOG_OUTPUT_FILE     = (1 << 1),
    LOG_OUTPUT_BOTH     = LOG_OUTPUT_CONSOLE | LOG_OUTPUT_FILE,
} LogOutput;


typedef struct LoggerConfig
{
    LogLevel    level;
    LogOutput   out;
    char        filename[32];

    uint8_t     include_color;
    uint8_t     include_timestamp;
    uint8_t     include_location;
    uint8_t     include_level;
} LoggerConfig;

LoggerConfig    getDefaultLoggerConfig(void);
void            loggerInit(LoggerConfig* config);
void            loggerTerminate(void);

void            logMessage(LogLevel level, const char* file, const char* func, uint32_t line, const char* fmt, ...);

#define LOG_DEBUG(...)      logMessage(LOG_LEVEL_DEBUG,     __FILE__, __func__, __LINE__, __VA_ARGS__);
#define LOG_INFO(...)       logMessage(LOG_LEVEL_INFO,      __FILE__, __func__, __LINE__, __VA_ARGS__);
#define LOG_WARNING(...)    logMessage(LOG_LEVEL_WARNING,   __FILE__, __func__, __LINE__, __VA_ARGS__);
#define LOG_ERROR(...)      logMessage(LOG_LEVEL_ERROR,     __FILE__, __func__, __LINE__, __VA_ARGS__);

#endif // LOGGER_H