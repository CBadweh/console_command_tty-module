# App Main UML Class Diagram

## Overview
This document contains a UML class diagram for the app_main.c file, showing the structs and their relationships.

## App Main Class Diagram

```mermaid
classDiagram
    class cmd_cmd_info {
        +const char* name
        +cmd_func func
        +const char* help
    }
    
    class cmd_client_info {
        +const char* name
        +int32_t num_cmds
        +cmd_cmd_info* cmds
        +int32_t* log_level_ptr
        +int32_t num_u16_pms
        +uint16_t* u16_pms
        +const char** u16_pm_names
    }
    
    class console_cfg {
        +enum ttys_instance_id ttys_instance_id
    }
    
    class ttys_cfg {
        +bool create_stream
        +bool send_cr_after_nl
    }
    
    class app_main_commands {
        +cmd_main_status()
        +cmd_main_hello()
    }
    
    class app_main_state {
        +int32_t log_level
        +cmd_cmd_info cmds[]
        +cmd_client_info cmd_info
    }
    
    cmd_client_info --> cmd_cmd_info
    app_main_state --> cmd_cmd_info
    app_main_state --> cmd_client_info
    app_main_state --> app_main_commands
    app_main_commands --> console_cfg
    app_main_commands --> ttys_cfg
```

## Struct Details

### cmd_cmd_info
- **Purpose**: Defines individual commands
- **Members**: 
  - `name` - Command name ("status", "hello")
  - `func` - Function pointer to command handler
  - `help` - Help text for the command
- **Usage**: Array of commands for the main module

### cmd_client_info
- **Purpose**: Registration info for command client
- **Members**:
  - `name` - Client name ("main")
  - `num_cmds` - Number of commands (2)
  - `cmds` - Pointer to array of cmd_cmd_info
  - `log_level_ptr` - Pointer to log level variable
  - `num_u16_pms` - Performance metrics count
  - `u16_pms` - Performance metrics array
  - `u16_pm_names` - Performance metric names
- **Usage**: Registered with command system

### console_cfg
- **Purpose**: Console configuration
- **Members**: `ttys_instance_id` - Which UART to use
- **Usage**: Passed to console_init()

### ttys_cfg
- **Purpose**: TTYS (UART) configuration
- **Members**: 
  - `create_stream` - Whether to create stream
  - `send_cr_after_nl` - Send CR after newline
- **Usage**: Passed to ttys_init()

### app_main_commands
- **Purpose**: Command handler functions
- **Functions**:
  - `cmd_main_status()` - Handle "main status" command
  - `cmd_main_hello()` - Handle "main hello" command
- **Usage**: Called by command system

### app_main_state
- **Purpose**: Application state and configuration
- **Members**:
  - `log_level` - Logging level
  - `cmds[]` - Array of command definitions
  - `cmd_info` - Command client registration
- **Usage**: Manages application state

## Key Relationships

1. **cmd_client_info contains cmd_cmd_info** - Client manages array of commands
2. **app_main_state contains cmd_cmd_info** - Application defines commands
3. **app_main_state contains cmd_client_info** - Application registers with command system
4. **app_main_commands use console_cfg/ttys_cfg** - Commands access configuration
5. **app_main_state contains app_main_commands** - Application owns command handlers

## Command Flow

1. **Registration**: app_main_state → cmd_client_info → cmd system
2. **Execution**: User input → console → cmd system → app_main_commands
3. **Configuration**: app_main_state → console_cfg/ttys_cfg → modules

