#include "../include/command_types.h"
#include <stdlib.h>
 
// ===================================================================
// STEP 1: Define your command functions
// ===================================================================

static int32_t motor_start(int32_t argc, const char** argv)
{
    int speed = 50;  // default speed
    
    if (argc >= 3) {
        speed = atoi(argv[2]);
        if (speed < 0 || speed > 100) {
            printf("Error: Speed must be 0-100\n");
            return -1;
        }
    }
    
    printf("🔄 Motor started at %d%% speed\n", speed);
    return 0;
}

static int32_t motor_stop(int32_t argc, const char** argv)
{
    printf("⏹️  Motor stopped\n");
    return 0;
}

static int32_t motor_direction(int32_t argc, const char** argv)
{
    if (argc < 3) {
        printf("Usage: motor direction <forward|reverse>\n");
        return -1;
    }
    
    const char* dir = argv[2];
    if (strcmp(dir, "forward") == 0) {
        printf("➡️  Motor direction: FORWARD\n");
    } else if (strcmp(dir, "reverse") == 0) {
        printf("⬅️  Motor direction: REVERSE\n");
    } else {
        printf("Error: Direction must be 'forward' or 'reverse'\n");
        return -1;
    }
    
    return 0;
}

static int32_t motor_info(int32_t argc, const char** argv)
{
    printf("Motor Information:\n");
    printf("  Status: Stopped\n");
    printf("  Speed: 0%%\n");
    printf("  Direction: Forward\n");
    printf("  Temperature: 25°C\n");
    return 0;
}

// ===================================================================
// STEP 2: Create command information array
// ===================================================================

static struct cmd_cmd_info motor_commands[] = {
    {
        .name = "start",
        .func = motor_start,
        .help = "Start motor [speed 0-100] (default: 50)",
    },
    {
        .name = "stop",
        .func = motor_stop,
        .help = "Stop motor",
    },
    {
        .name = "direction",
        .func = motor_direction,
        .help = "Set direction <forward|reverse>",
    },
    {
        .name = "info",
        .func = motor_info,
        .help = "Get motor information",
    },
};

// ===================================================================
// STEP 3: Create client information structure
// ===================================================================

static struct cmd_client_info motor_client = {
    .name = "motor",
    .num_cmds = 4,
    .cmds = motor_commands,
};

// ===================================================================
// STEP 4: Register function
// ===================================================================

void register_motor_commands(void)
{
    cmd_register(&motor_client);
}

// ===================================================================
// Example usage after registration:
// 
// User can type:
//   motor start        -> Start at 50% speed
//   motor start 75     -> Start at 75% speed
//   motor stop         -> Stop motor
//   motor direction forward   -> Set forward direction
//   motor direction reverse   -> Set reverse direction
//   motor info         -> Show motor information
//   help motor         -> Show help for all motor commands
// ===================================================================
