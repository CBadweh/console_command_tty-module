# Simplified Command Module for Learning

This is a simplified version of the embedded system codebase that focuses only on the command module functionality. It removes all the complex modules that aren't essential for understanding how the command system works.

## What's Included

### Essential Modules (Kept)
- **`cmd`** - The command module itself (parsing and executing commands)
- **`console`** - Console interface that handles user input and calls the command module
- **`ttys`** - Terminal interface (UART communication for serial console)
- **`log`** - Logging system (used by command module for debug output)
- **`module`** - Common definitions and error codes

### Removed Modules
- `blinky` - LED blinking module
- `dio` - Digital I/O module  
- `gps_gtu7` - GPS module
- `i2c` - I2C communication module
- `mem` - Memory management module
- `tmphm` - Temperature/humidity sensor module
- `tmr` - Timer module
- `stat` - Statistics module

## How to Use This Simplified Version

### 1. Replace the main files:
- Replace `Core/Src/main.c` with `Core/Src/main_simple.c`
- Replace `app1/app_main.c` with `app1/app_main_simple.c`

### 2. Available Commands
The simplified system provides these commands:

```
> help                    # Show all available commands
> main status             # Show error counters
> main status clear       # Clear error counters  
> main hello              # Say "Hello, World!"
> main hello [name]       # Say hello to a specific name
> main log                # Show current log level
> main log debug          # Set log level to debug
> main pm                 # Show performance measurements
> main pm clear           # Clear performance measurements

# Example module commands:
> example status          # Show example module status
> example echo <message>  # Echo a message back
> example add <num1> <num2> # Add two numbers
> example count           # Show call counter
> example count reset     # Reset call counter
> example log             # Show example log level
> example log debug       # Set example log level to debug
```

## Understanding the Command System

### 1. Command Flow
```
User types command → Console receives input → Console calls cmd_execute() → Command module parses and routes → Client callback executes
```

### 2. Key Files to Study

**`modules/cmd/cmd.c`** - The heart of the command system:
- `cmd_init()` - Initialize the command module
- `cmd_register()` - Register a client's commands
- `cmd_execute()` - Parse and execute commands
- `cmd_parse_args()` - Helper for argument parsing

**`modules/console/console.c`** - Console interface:
- `console_run()` - Main loop that reads user input
- `printc()` - Safe printf for console output

**`app1/app_main_simple.c`** - Main application:
- Shows how to register commands with the command module
- Contains example command handlers

**`modules/example/example.c`** - Example module:
- Demonstrates how to create a new module with commands
- Shows different command patterns (status, echo, math, counters)

### 3. Command Registration Pattern
```c
// Define command handlers
static int32_t cmd_main_status(int32_t argc, const char** argv);
static int32_t cmd_main_hello(int32_t argc, const char** argv);

// Define command info array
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

// Register with command module
static struct cmd_client_info cmd_info = {
    .name = "main",
    .num_cmds = ARRAY_SIZE(cmds),
    .cmds = cmds,
    .log_level_ptr = &log_level,
    .num_u16_pms = NUM_U16_PMS,
    .u16_pms = cnts_u16,
    .u16_pm_names = cnts_u16_names,
};

cmd_register(&cmd_info);
```

### 4. Command Handler Pattern
```c
static int32_t cmd_main_hello(int32_t argc, const char** argv)
{
    // argc = number of arguments (including "main" and "hello")
    // argv = array of argument strings
    
    if (argc > 3) {
        printc("Usage: main hello [name]\n");
        return MOD_ERR_BAD_CMD;
    }

    if (argc == 3) {
        printc("Hello, %s!\n", argv[2]);  // argv[2] is the name
    } else {
        printc("Hello, World!\n");
    }

    return 0;
}
```

## Built-in Features

The command module automatically provides these features for all registered clients:

1. **Help Commands**: `help`, `main help`, `?`
2. **Log Level Management**: `main log`, `main log debug`
3. **Performance Measurements**: `main pm`, `main pm clear`
4. **Wildcard Commands**: `* log`, `* log debug`

## Learning Path

1. **Start with `app_main_simple.c`** - See how a client registers commands
2. **Study `cmd.c`** - Understand how commands are parsed and routed
3. **Look at `console.c`** - See how user input is handled
4. **Try the commands** - Experiment with the available commands
5. **Add your own commands** - Modify the example to add new functionality

This simplified version removes the complexity while keeping all the essential concepts needed to understand the command module architecture.
