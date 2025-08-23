# Command Registration Sandbox

This sandbox provides a complete, runnable example of the command registration system used in embedded systems. You can experiment with creating, registering, and executing commands without affecting your main project.

## Quick Start

### 1. Compile and Run
```bash
cd sandbox
gcc -o sandbox main.c src/command_system.c examples/led_example.c examples/motor_example.c
./sandbox
```

Or use the Makefile:
```bash
cd sandbox
make run
``` 

### 2. Try These Commands
```
> help                    # Show all available commands
> led on                  # Turn LED on
> led off                 # Turn LED off
> led blink               # Blink 3 times (default)
> led blink 5             # Blink 5 times
> motor start             # Start motor at 50% speed
> motor start 75          # Start motor at 75% speed
> motor direction forward # Set direction to forward
> motor info              # Get motor information
> help led                # Show LED commands only
> help motor              # Show motor commands only
> quit                    # Exit sandbox
```

## File Structure

```
sandbox/
├── README.md              # This file
├── Makefile              # Build configuration
├── main.c                # Main program with console
├── include/
│   └── command_types.h   # Type definitions and function declarations
├── src/
│   └── command_system.c  # Core command registration and execution
└── examples/
    ├── led_example.c     # LED command module example
    └── motor_example.c   # Motor command module example
```

## How It Works

### 1. **Define Command Functions** (examples/led_example.c)
```c
static int32_t led_on(int32_t argc, const char** argv)
{
    printf("🔴 LED turned ON!\n");
    return 0;
}
```

### 2. **Create Command Array** (examples/led_example.c)
```c
static struct cmd_cmd_info led_commands[] = {
    {
        .name = "on",
        .func = led_on,
        .help = "Turn LED on",
    },
    // ... more commands
};
```

### 3. **Create Client Structure** (examples/led_example.c)
```c
static struct cmd_client_info led_client = {
    .name = "led",
    .num_cmds = 4,
    .cmds = led_commands,
};
```

### 4. **Register with System** (main.c)
```c
cmd_init();                    # Initialize system
register_led_commands();       # Register LED module
register_motor_commands();     # Register motor module
```

### 5. **Execute Commands** (src/command_system.c)
- User types: `led on`
- System finds "led" client
- System finds "on" command in LED client
- System calls `led_on()` function

## Key Concepts

### Command Hierarchy
```
Client (led) 
├── Command (on)    → Function (led_on)
├── Command (off)   → Function (led_off)
├── Command (blink) → Function (led_blink)
└── Command (status)→ Function (led_status)
```

### Data Structures
```c
cmd_client_info        # Groups commands under a name (e.g., "led")
    ↓ contains
cmd_cmd_info[]         # Array of commands (e.g., "on", "off")
    ↓ contains
function pointers      # Actual functions to execute
```

### User Experience
```
Input:  "led blink 5"
Parse:  ["led", "blink", "5"]
Find:   Client "led"
Find:   Command "blink" in LED client  
Call:   led_blink(3, ["led", "blink", "5"])
Output: "💡 LED blinking 5 times"
```

## Adding Your Own Commands

### Step 1: Create a new example file
```c
// examples/your_example.c
#include "../include/command_types.h"

static int32_t your_function(int32_t argc, const char** argv) {
    printf("Your command executed!\n");
    return 0;
}

static struct cmd_cmd_info your_commands[] = {
    { .name = "test", .func = your_function, .help = "Test command" },
};

static struct cmd_client_info your_client = {
    .name = "your",
    .num_cmds = 1,
    .cmds = your_commands,
};

void register_your_commands(void) {
    cmd_register(&your_client);
}
```

### Step 2: Add to main.c
```c
// Add declaration
void register_your_commands(void);

// Add registration call
register_your_commands();
```

### Step 3: Add to compilation
```bash
gcc -o sandbox main.c src/command_system.c examples/led_example.c examples/motor_example.c examples/your_example.c
```

## Learning Exercises

1. **Add a new command** to the LED module (e.g., "brightness")
2. **Create a temperature sensor module** with commands like "read", "calibrate"
3. **Add command arguments** that change behavior (see motor speed example)
4. **Add error handling** for invalid arguments
5. **Implement command history** in the console

## Comparison to Real Embedded System

| Sandbox | Real Embedded System |
|---------|---------------------|
| `printf()` | `printc()` via UART |
| `fgets()` | UART input buffer |
| `main()` console loop | `console_run()` in main loop |
| Simple parsing | More robust tokenization |
| Function calls | Function calls (same!) |

The core concept is identical - this sandbox just replaces UART I/O with standard I/O for easier testing on your computer.

## Next Steps

1. **Experiment** with the existing commands
2. **Read the source code** to understand the implementation
3. **Add your own commands** following the examples
4. **Return to your embedded project** and apply what you learned

The patterns you learn here apply directly to your STM32 project!
