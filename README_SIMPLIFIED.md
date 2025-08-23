# Simplified Command Module for Learning

This is a **simplified** version of the embedded system codebase that shows the essential parts needed to understand the command module functionality. Complex initialization and error handling have been removed, but **complex argument parsing features are preserved** for learning purposes.

## 🎯 **What's Included (Simplified but Feature-Rich)**

### Core Modules (Simplified)
- **`cmd`** - Command parsing and execution (with complex features)
- **`console`** - Console input/output (simplified)  
- **`ttys`** - Terminal interface (UART communication)
- **`log`** - Basic logging system

### What Was Removed
- ❌ Complex error handling and error counters
- ❌ Performance metrics and monitoring
- ❌ Complex initialization sequences

### What Was Kept (Complex Features)
- ✅ **Wildcard commands** (`* log`, `* log debug`)
- ✅ **Log level management** (`main log`, `main log debug`)
- ✅ **Complex argument parsing** (`cmd_parse_args` with format strings)
- ✅ **Help system** (`help`, `main help`)
- ✅ **Status commands** (`main status`)

## 🚀 **How to Use This Simplified Version**

### 1. Build and Flash
```bash
# Build the simplified version
ci-cd-tools/build.bat Debug all

# Flash to your device
ci-cd-tools/flash.bat Debug
```

### 2. Available Commands (Feature-Rich)
```
> help                    # Show all available commands
> main status             # Show main status
> main status clear       # Clear main status
> main hello              # Say "Hello, World!"
> main hello [name]       # Say hello to a specific name
> main log                # Show current log level
> main log debug          # Set log level to debug
> * log                   # Show all modules' log levels
> * log debug             # Set all modules to debug level
```

## 📚 **Understanding the Simplified Command System**

### 1. Command Flow (Simplified)
```
User types command → Console receives input → Console calls cmd_execute() → Command module parses and routes → Client callback executes
```

### 2. Key Files to Study (Simplified)

**`app1/app_main.c`** - Simplified main application:
- Shows basic module initialization (no error handling)
- Demonstrates command registration with complex features
- Contains example command handlers

**`modules/cmd/cmd.c`** - Simplified command module (with complex features):
- `cmd_init()` - Initialize command module
- `cmd_register()` - Register a client's commands  
- `cmd_execute()` - Parse and execute commands (with wildcards, log management)
- `cmd_parse_args()` - Complex argument parsing with format strings

**`modules/console/console.c`** - Simplified console:
- `console_run()` - Main loop that reads user input
- `printc()` - Safe printf for console output
- Basic line discipline (echo, backspace)

### 3. Command Registration Pattern (Simplified)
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
    .num_cmds = 2,
    .cmds = cmds,
    .log_level_ptr = &log_level,
};

cmd_register(&cmd_info);
```

### 4. Complex Argument Parsing Example
```c
// Using cmd_parse_args with format strings
struct cmd_arg_val arg_vals[2];
if (cmd_parse_args(argc-2, argv+2, "ui", arg_vals) != 2) {
    printc("Usage: command <unsigned> <integer>\n");
    return MOD_ERR_BAD_CMD;
}
uint32_t val1 = arg_vals[0].val.u;
int32_t val2 = arg_vals[1].val.i;
```

## 🎓 **Learning Path (Simplified)**

1. **Start with `app_main.c`** - See command registration with complex features
2. **Study `cmd.c`** - Understand command parsing, wildcards, and log management
3. **Look at `console.c`** - See basic user input handling
4. **Try the commands** - Experiment with wildcards and log management
5. **Add your own commands** - Use complex argument parsing in your commands

## ✅ **Build Status: SUCCESS**

The simplified command system builds successfully! You can now:

1. **Build**: `ci-cd-tools/build.bat Debug all` ✅
2. **Flash**: `ci-cd-tools/flash.bat Debug`
3. **Learn**: Focus on command system concepts with complex features preserved

## 🎯 **What Was Changed (Simplified)**

### Files Simplified:
- **`app1/app_main.c`** - Removed error handling, kept complex command features
- **`modules/cmd/cmd.c`** - Kept wildcard commands, log management, complex argument parsing
- **`modules/console/console.c`** - Simplified but functional

### What You Get:
- **Simplified structure** - Easy to understand initialization
- **Complex features preserved** - Wildcards, log management, argument parsing
- **Core concepts** - Focus on command architecture
- **Working example** - Functional command system with advanced features

This simplified version maintains the complex argument parsing and command features while removing the overwhelming initialization complexity! 🚀
