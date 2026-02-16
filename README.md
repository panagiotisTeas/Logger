# Logger

A lightweight, thread-safe logging library for C with configurable output formatting and multiple log levels.

## Features

- Four log levels: `DEBUG` • `INFO` • `WARNING` • `ERROR`
- Thread-safe
- Output to:
  - Console (with ANSI colors – optional)
  - File (optional)
  - Both
- Configurable output format:
  - Timestamp
  - File/function/line location
  - Log level prefix
- Very small footprint
- CMake-based build
- Simple macro-based usage: `LOG_DEBUG()`, `LOG_INFO()`, etc.

## Example Output

```text
[2026-02-16 17:20:47][DEBUG][basic_usage.c:main:8]: This is a Debug Message!
[2026-02-16 17:20:47][INFO][basic_usage.c:main:9]: This is an Info Message!
[2026-02-16 17:20:47][WARNING][basic_usage.c:main:10]: This is a Warning Message!
[2026-02-16 17:20:47][ERROR][basic_usage.c:main:11]: This is an Error Message!
```

(Colors are enabled by default on console when supported)

## Building

### Requirements

- CMake > 3.22
- C compiler with C11 support
- Unix system (It needs pthread)

Build with cmake:

```sh
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

Or include it as a subdirectory in your project:

```cmake
add_subdirectory(external/logger)
target_link_libraries(your_target PRIVATE loggerlib)
target_include_directories(your_target PRIVATE external/logger/include)
```

To build with examples:

```sh
cmake .. -DBUILD_EXAMPLES=ON    # build examples
```

## Quick Start

Basic usage:

```c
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
    return 0;
}
```

or with custom configuration:

```c
#include "logger.h"

int main()
{
    LoggerConfig config = {
        .level              = LOG_LEVEL_INFO,        // Only log INFO and above
        .out                = LOG_OUTPUT_FILE,       // Log to file only
        .filename           = "logs/app.log",      // Custom log file
        .include_color      = 0,                     // Disable colors
        .include_timestamp  = 1,                     // Include timestamps
        .include_location   = 0,                     // Hide file/line info
        .include_level      = 1                      // Show log level
    };
    
    loggerInit(&config);
    
    LOG_DEBUG("This won't be logged (below INFO level)");
    LOG_INFO("Application started");
    LOG_ERROR("Critical error occurred");
    
    loggerTerminate();
    return 0;
}
```

## API Overview

### Main Functions

```c
LoggerConfig getDefaultLoggerConfig(void);  // Returns a default logger configuration
void loggerInit(LoggerConfig* config);      // Initializes the logger with the provided configuration. Must be called before logging.
void loggerTerminate(void);                 // Cleans up logger resources and closes open file handles. Should be called before program exit.
```

### Log Levels

```c
typedef enum LogLevel {
    LOG_LEVEL_DEBUG,    // Detailed debugging information
    LOG_LEVEL_INFO,     // General informational messages
    LOG_LEVEL_WARNING,  // Warning messages
    LOG_LEVEL_ERROR     // Error messages
} LogLevel;
```

### Log Output Options

```c
typedef enum LogOutput {
    LOG_OUTPUT_CONSOLE,  // Output to stdout only
    LOG_OUTPUT_FILE,     // Output to file only
    LOG_OUTPUT_BOTH      // Output to both console and file
} LogOutput;
```

### Default Logger

- Level: DEBUG
- Output: Both console and file
- Filename: "logs/app.log"
- All formatting options enabled

### Logging Macros

```c
LOG_DEBUG(format, ...)    // Log a debug message
LOG_INFO(format, ...)     // Log an info message
LOG_WARNING(format, ...)  // Log a warning message
LOG_ERROR(format, ...)    // Log an error message
```

## Project Layout

```
├── include/
│   └── logger.h
├── src/
│   └── logger.c
└── examples/
    └── basic_usage.c
```

## Planned / Possible Future Features

- Rotating log files
- Async logging (queue + thread)
- ...

## License

[MIT](LICENSE)