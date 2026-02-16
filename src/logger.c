#include "logger.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <pthread.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>

#define MAX_FORMATTED_STRING_LENGTH 1024

typedef struct LoggerState
{
    LoggerConfig*   config;
    FILE*           file;
    pthread_mutex_t log_mutex;
} LoggerState;

static LoggerState g_logger = {0};

static const char* level_str[] = {"DEBUG",    "INFO",     "WARNING",  "ERROR"};
static const char* color_str[] = {"\033[36m", "\033[32m", "\033[33m", "\033[31m"};

LoggerConfig 
getDefaultLoggerConfig(void)
{
    return (LoggerConfig){
        .level              = LOG_LEVEL_DEBUG,
        .out                = LOG_OUTPUT_BOTH,
        .filename           = "logs/app.log",
        .include_color      = 1,
        .include_timestamp  = 1,
        .include_location   = 1,
        .include_level      = 1
    };
}

void 
loggerInit(LoggerConfig* config)
{
    assert(config != NULL);
    g_logger.config = config;

    if (config->out & LOG_OUTPUT_FILE)
    {
        g_logger.file = fopen(config->filename, "a");
        if (g_logger.file == NULL)
        {
            fprintf(stderr, "[ERROR]: Failed to open file \"%s\"!\n", config->filename);
            exit(EXIT_FAILURE);
        }
    }

    pthread_mutex_init(&g_logger.log_mutex, NULL);
}

void 
loggerTerminate(void)
{
    if (g_logger.file != NULL)
    {
        fclose(g_logger.file);
        g_logger.file = NULL;
    }

    pthread_mutex_destroy(&g_logger.log_mutex);
}

void 
logMessage(LogLevel level, const char* file, const char* func, uint32_t line, const char* fmt, ...)
{
    assert(file != NULL);
    assert(func != NULL);
    assert(fmt != NULL);

    if (level < g_logger.config->level)
        return;

    const char* filename = strrchr(file, '/');
    if (filename != NULL)
        filename++;
    else
        filename = file;

    pthread_mutex_lock(&g_logger.log_mutex);

    char formatted_string[MAX_FORMATTED_STRING_LENGTH];
    uint32_t offset = 0;

    if (g_logger.config->include_timestamp == 1)
    {
        time_t now           = time(NULL);
        struct tm* tm_info   = localtime(&now);
        offset              += strftime(formatted_string + offset, 
                                        MAX_FORMATTED_STRING_LENGTH - offset,
                                        "[%Y-%m-%d %H:%M:%S]",
                                        tm_info);
    }

    if (g_logger.config->include_level == 1)
    {
        offset += snprintf(formatted_string + offset,
                           MAX_FORMATTED_STRING_LENGTH - offset,
                           "[%s]",
                           level_str[level]);
    }

    if (g_logger.config->include_location == 1)
    {
        offset += snprintf(formatted_string + offset,
                           MAX_FORMATTED_STRING_LENGTH - offset,
                           "[%s:%s:%d]: ",
                           filename, func, line);
    }

    va_list args;
    va_start(args,fmt);
    offset += vsnprintf(formatted_string + offset,
                       MAX_FORMATTED_STRING_LENGTH - offset,
                       fmt,
                       args);
    va_end(args);
    
    if (g_logger.config->out & LOG_OUTPUT_CONSOLE)
    {
        if (g_logger.config->include_color == 1)
            fprintf(stdout, "%s%s\033[0m\n", color_str[level], formatted_string);
        else
            fprintf(stdout, "%s\n", formatted_string);
        fflush(stdout);
    }

    if ((g_logger.config->out & LOG_OUTPUT_FILE) && (g_logger.file != NULL))
    {
        fprintf(g_logger.file, "%s\n", formatted_string);
        fflush(g_logger.file);
    }

    pthread_mutex_unlock(&g_logger.log_mutex);
}
