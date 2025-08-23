#include "../include/command_types.h"
  
// Simple motor commands
static int32_t motor_start(int32_t argc, const char** argv)
{
    printf("🔄 Motor started\n");
    return 0;
}

static int32_t motor_stop(int32_t argc, const char** argv)
{
    printf("⏹️  Motor stopped\n");
    return 0;
}

// Command array
static struct cmd_cmd_info motor_commands[] = {
    {
        .name = "start",
        .func = motor_start,
        .help = "Start motor",
    },
    {
        .name = "stop",
        .func = motor_stop,
        .help = "Stop motor",
    },
};

// Client structure
static struct cmd_client_info motor_client = {
    .name = "motor",
    .num_cmds = 2,
    .cmds = motor_commands,
};

// Registration function
void register_motor_commands(void)
{
    cmd_register(&motor_client);
}
