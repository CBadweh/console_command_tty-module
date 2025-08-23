#include "../include/command_types.h"
#include <stdlib.h>

// ===================================================================
// STEP 1: Define your command functions
// ===================================================================

static int32_t led_on(int32_t argc, const char** argv)
{
    printf("🔴 LED turned ON!\n");
    return 0;
}

static int32_t led_off(int32_t argc, const char** argv)
{
    printf("⚫ LED turned OFF!\n");
    return 0;
}

static int32_t led_blink(int32_t argc, const char** argv)
{
    int times = 3;  // default
    
    if (argc >= 3) {
        times = atoi(argv[2]);
    }
    
    printf("💡 LED blinking %d times\n", times);
    for (int i = 0; i < times; i++) {
        printf("  🔴 ON... ⚫ OFF...\n");
    }
    return 0;
}

static int32_t led_status(int32_t argc, const char** argv)
{
    printf("LED Status: OFF (simulated)\n");
    printf("Usage: led <on|off|blink|status>\n");
    return 0;
}

// ===================================================================
// STEP 2: Create command information array
// ===================================================================

static struct cmd_cmd_info led_commands[] = {
    {
        .name = "on",
        .func = led_on,
        .help = "Turn LED on",
    },
    {
        .name = "off",
        .func = led_off,
        .help = "Turn LED off",
    },
    {
        .name = "blink",
        .func = led_blink,
        .help = "Blink LED [times] (default: 3)",
    },
    {
        .name = "status",
        .func = led_status,
        .help = "Get LED status",
    },
};

// ===================================================================
// STEP 3: Create client information structure
// ===================================================================

static struct cmd_client_info led_client = {
    .name = "led",
    .num_cmds = 4,  // Number of commands in the array
    .cmds = led_commands,
};

// ===================================================================
// STEP 4: Register function
// ===================================================================

void register_led_commands(void)
{
    cmd_register(&led_client);
}

// ===================================================================
// Example usage after registration:
// 
// User can type:
//   led on       -> Calls led_on()
//   led off      -> Calls led_off()
//   led blink    -> Calls led_blink() with default 3 times
//   led blink 5  -> Calls led_blink() with 5 times
//   led status   -> Calls led_status()
//   help led     -> Shows help for all LED commands
// ===================================================================

 