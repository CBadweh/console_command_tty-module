#include "../include/command_types.h"
#include <stdlib.h>

// ===================================================================
// COMMAND MODULE TEMPLATE
// ===================================================================
// 
// To create a new command module:
// 1. Copy this template file
// 2. Replace "MODULE_NAME" with your module name (e.g., "motor", "sensor")
// 3. Replace "MODULE_NAME_UPPER" with uppercase version (e.g., "MOTOR", "SENSOR")
// 4. Define your command functions
// 5. Update the command array
// 6. Update the client structure
// 7. Update the register function name
// ===================================================================

// ===================================================================
// STEP 1: Define your command functions
// ===================================================================

static int32_t MODULE_NAME_command1(int32_t argc, const char** argv)
{
    printf("MODULE_NAME_UPPER: Command 1 executed!\n");
    // TODO: Add your command logic here
    return 0;
}

static int32_t MODULE_NAME_command2(int32_t argc, const char** argv)
{
    printf("MODULE_NAME_UPPER: Command 2 executed!\n");
    // TODO: Add your command logic here
    
    // Example: Handle optional arguments
    if (argc >= 3) {
        int value = atoi(argv[2]);
        printf("  Parameter: %d\n", value);
    }
    
    return 0;
}

static int32_t MODULE_NAME_status(int32_t argc, const char** argv)
{
    printf("MODULE_NAME_UPPER Status: Ready\n");
    printf("Usage: MODULE_NAME <command1|command2|status>\n");
    return 0;
}

// ===================================================================
// STEP 2: Create command information array
// ===================================================================

static struct cmd_cmd_info MODULE_NAME_commands[] = {
    {
        .name = "command1",
        .func = MODULE_NAME_command1,
        .help = "Execute command 1",
    },
    {
        .name = "command2",
        .func = MODULE_NAME_command2,
        .help = "Execute command 2 [parameter]",
    },
    {
        .name = "status",
        .func = MODULE_NAME_status,
        .help = "Get MODULE_NAME status",
    },
};

// ===================================================================
// STEP 3: Create client information structure
// ===================================================================

static struct cmd_client_info MODULE_NAME_client = {
    .name = "MODULE_NAME",
    .num_cmds = 3,  // Update this to match the number of commands in the array
    .cmds = MODULE_NAME_commands,
};

// ===================================================================
// STEP 4: Register function
// ===================================================================

void register_MODULE_NAME_commands(void)
{
    cmd_register(&MODULE_NAME_client);
}

// ===================================================================
// USAGE INSTRUCTIONS:
// ===================================================================
// 
// 1. Copy this template to a new file (e.g., sensor_example.c)
// 2. Replace all instances of:
//    - MODULE_NAME -> your module name (e.g., "sensor")
//    - MODULE_NAME_UPPER -> uppercase version (e.g., "SENSOR")
//    - command1, command2 -> your actual command names
// 
// 3. In main.c, add:
//    extern void register_MODULE_NAME_commands(void);
//    register_MODULE_NAME_commands();
// 
// 4. Update the Makefile to include your new .c file
// 
// Example usage after registration:
//   MODULE_NAME command1       -> Calls MODULE_NAME_command1()
//   MODULE_NAME command2       -> Calls MODULE_NAME_command2()
//   MODULE_NAME command2 5     -> Calls MODULE_NAME_command2() with parameter
//   MODULE_NAME status         -> Calls MODULE_NAME_status()
//   help MODULE_NAME           -> Shows help for all MODULE_NAME commands
// ===================================================================
