#include "logger.h"

int main()
{
    LoggerConfig config = getDefaultLoggerConfig();
    loggerInit(&config);
    
    LOG_DEBUG("This is a Debug Message!");
    LOG_INFO("This is an Info Message!");
    LOG_WARNING("This is a Warning Message!");
    LOG_ERROR("This is an Error Message!");

    loggerTerminate();
}