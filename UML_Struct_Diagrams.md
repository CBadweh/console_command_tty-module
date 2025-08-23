# UML Struct Diagrams for Core Command System

## Overview
This document contains UML class diagrams showing the struct relationships for the core command system components: `app_main.c`, `console.c`, and `cmd.c`.

## Core Command System Architecture

```mermaid
classDiagram
    %% Command System (cmd.c)
    class cmd_cmd_info {
        name
        func
        help
    }
    
    class cmd_client_info {
        name
        num_cmds
        cmds
        log_level_ptr
        num_u16_pms
        u16_pms
        u16_pm_names
    }
    
    class cmd_arg_val {
        type
        val
    }
    
    class cmd_cfg {
        empty
    }
    
    %% Console Module (console.c)
    class console_cfg {
        ttys_instance_id
    }
    
    class console_state {
        cfg
        cmd_bfr
        num_cmd_bfr_chars
        first_run_done
    }
    
    %% App Main (app_main.c)
    class app_main_cmds {
        status
        hello
    }
    
    class app_main_cmd_info {
        name: "main"
        num_cmds: 2
        cmds
        log_level_ptr
    }
    
    %% Relationships
    %% Command System Internal
    cmd_client_info --> cmd_cmd_info
    cmd_client_info --> cmd_arg_val
    
    %% Console Module
    console_state --> console_cfg
    
    %% App Main Integration
    app_main_cmd_info --> app_main_cmds
    app_main_cmd_info --> cmd_client_info
    
    %% System Integration
    console_state --> cmd_client_info
```

## Detailed Struct Definitions

### Command System (cmd.c)
```c
// Function signature for command handlers
typedef int32_t (*cmd_func)(int32_t argc, const char** argv);

// Information about a single command
struct cmd_cmd_info {
    const char* const name;     // Command name
    const cmd_func func;        // Command function pointer
    const char* const help;     // Help text
};

// Information provided by command clients
struct cmd_client_info {
    const char* const name;          // Client name (first command token)
    const int32_t num_cmds;          // Number of commands
    const struct cmd_cmd_info* const cmds; // Array of command info
    int32_t* const log_level_ptr;    // Pointer to log level variable (optional)
    const int32_t num_u16_pms;       // Number of performance metrics
    uint16_t* const u16_pms;         // Array of performance metrics
    const char* const* const u16_pm_names; // Names of performance metrics
};

// Argument value union for command parsing
struct cmd_arg_val {
    char type;
    union {
        void*       p;
        uint8_t*    p8;
        uint16_t*   p16;
        uint32_t*   p32;
        int32_t     i;
        uint32_t    u;
        const char* s;
    } val;
};

// Command module configuration (currently empty)
struct cmd_cfg {
    // FUTURE - currently empty
};
```

### Console Module (console.c)
```c
// Console configuration
struct console_cfg {
    enum ttys_instance_id ttys_instance_id;
};

// Console runtime state
struct console_state {
    struct console_cfg cfg;
    char cmd_bfr[80];              // Command buffer
    uint16_t num_cmd_bfr_chars;    // Number of characters in buffer
    bool first_run_done;           // First run flag
};
```

### App Main (app_main.c)
```c
// Command functions defined in app_main.c
static int32_t cmd_main_status(int32_t argc, const char** argv);
static int32_t cmd_main_hello(int32_t argc, const char** argv);

// Array of commands for the main module
static struct cmd_cmd_info cmds[] = {
    {
        .name = "status",
        .func = cmd_main_status,
        .help = "Get main status, usage: main status [clear]",
    },
    {
        .name = "hello",
        .func = cmd_main_hello,
        .help = "Say hello, usage: main hello [name]",
    },
};

// Command client info for the main module
static struct cmd_client_info cmd_info = {
    .name = "main",
    .num_cmds = 2,
    .cmds = cmds,
    .log_level_ptr = &log_level,
};
```

## Key Relationships

1. **Command Registration**: `app_main.c` creates a `cmd_client_info` struct and registers it with the command system
2. **Command Execution**: `console.c` processes user input and calls `cmd_execute()` from `cmd.c`
3. **Command Dispatch**: `cmd.c` looks up commands in registered `cmd_client_info` arrays and calls the appropriate functions
4. **State Management**: Each module maintains its own state through dedicated structs

## Data Flow

1. **User Input**: `console_state` captures user input in `cmd_bfr`
2. **Command Parsing**: `cmd_execute()` parses the command line into tokens
3. **Command Lookup**: System searches through registered `cmd_client_info` arrays
4. **Function Call**: When found, calls the appropriate `cmd_func` from `cmd_cmd_info`
5. **Response**: Function returns result which is displayed to user

## Design Patterns

1. **Command Pattern**: `cmd_cmd_info` and `cmd_client_info` implement a flexible command system
2. **Registry Pattern**: `cmd.c` maintains a registry of command clients
3. **State Pattern**: Each module has dedicated state structs for runtime data
4. **Configuration Pattern**: Each module has configuration structs for initialization
