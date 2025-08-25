# Command Module Template

This directory contains a template for creating new command modules in the command system.

## Files

- `command_module_template.c` - Template file for new command modules
- `led_example.c` - Example LED command module
- `motor_example.c` - Example motor command module

## How to Create a New Command Module

### Step 1: Copy the Template

```bash
cp command_module_template.c your_module_example.c
```

### Step 2: Replace Placeholders

In your new file, replace all instances of:

- `MODULE_NAME` → your module name (e.g., "sensor", "display", "network")
- `MODULE_NAME_UPPER` → uppercase version (e.g., "SENSOR", "DISPLAY", "NETWORK")
- `command1`, `command2` → your actual command names

### Step 3: Define Your Commands

Replace the example functions with your actual command implementations:

```c
static int32_t sensor_read(int32_t argc, const char** argv)
{
    printf("SENSOR: Reading sensor data...\n");
    // Your sensor reading logic here
    return 0;
}

static int32_t sensor_calibrate(int32_t argc, const char** argv)
{
    printf("SENSOR: Calibrating sensor...\n");
    // Your calibration logic here
    return 0;
}
```

### Step 4: Update Command Array

Update the command array with your actual commands:

```c
static struct cmd_cmd_info sensor_commands[] = {
    {
        .name = "read",
        .func = sensor_read,
        .help = "Read sensor data",
    },
    {
        .name = "calibrate",
        .func = sensor_calibrate,
        .help = "Calibrate sensor",
    },
    // Add more commands as needed
};
```

### Step 5: Update Client Structure

Update the client structure with your module name and command count:

```c
static struct cmd_client_info sensor_client = {
    .name = "sensor",
    .num_cmds = 2,  // Update this number
    .cmds = sensor_commands,
};
```

### Step 6: Update Register Function

Update the register function name:

```c
void register_sensor_commands(void)
{
    cmd_register(&sensor_client);
}
```

### Step 7: Add to main.c

In `main.c`, add:

```c
// Add this with other extern declarations
extern void register_sensor_commands(void);

// Add this in the registration section
register_sensor_commands();
```

### Step 8: Update Makefile

Add your new .c file to the Makefile compilation:

```makefile
SOURCES = main.c src/command_system.c examples/led_example.c examples/motor_example.c examples/sensor_example.c
```

## Example: Creating a Sensor Module

Here's a complete example of what a sensor module might look like:

```c
#include "../include/command_types.h"
#include <stdlib.h>

static int32_t sensor_read(int32_t argc, const char** argv)
{
    printf("SENSOR: Reading sensor data...\n");
    printf("  Temperature: 25.5°C\n");
    printf("  Humidity: 60%%\n");
    return 0;
}

static int32_t sensor_calibrate(int32_t argc, const char** argv)
{
    printf("SENSOR: Calibrating sensor...\n");
    printf("  Calibration complete!\n");
    return 0;
}

static int32_t sensor_status(int32_t argc, const char** argv)
{
    printf("SENSOR Status: Active\n");
    printf("Usage: sensor <read|calibrate|status>\n");
    return 0;
}

static struct cmd_cmd_info sensor_commands[] = {
    {
        .name = "read",
        .func = sensor_read,
        .help = "Read sensor data",
    },
    {
        .name = "calibrate",
        .func = sensor_calibrate,
        .help = "Calibrate sensor",
    },
    {
        .name = "status",
        .func = sensor_status,
        .help = "Get sensor status",
    },
};

static struct cmd_client_info sensor_client = {
    .name = "sensor",
    .num_cmds = 3,
    .cmds = sensor_commands,
};

void register_sensor_commands(void)
{
    cmd_register(&sensor_client);
}
```

## Usage After Registration

Once registered, users can type:

```
> sensor read        # Calls sensor_read()
> sensor calibrate   # Calls sensor_calibrate()
> sensor status      # Calls sensor_status()
> help sensor        # Shows help for all sensor commands
```

## Best Practices

1. **Use descriptive command names** that clearly indicate what the command does
2. **Provide helpful error messages** when commands fail
3. **Include parameter validation** in your command functions
4. **Write clear help text** for each command
5. **Follow the naming convention** established by existing modules
6. **Test your commands** thoroughly before integrating

## Template Structure

The template follows this consistent structure:

1. **Include statements** - Required headers
2. **Command functions** - Your actual command implementations
3. **Command array** - Maps command names to functions
4. **Client structure** - Module information
5. **Register function** - Registers the module with the system
6. **Documentation** - Usage instructions and examples

This structure ensures all command modules work consistently with the command system.
