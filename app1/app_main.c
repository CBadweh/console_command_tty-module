/*
 * @brief Ultra-simplified main application for learning command module
 *
 * This file shows only the essential parts needed to understand the command system.
 * All error handling, performance metrics, and complex initialization removed.
 *
 * MIT License
 * 
 * Copyright (c) 2021 Eugene R Schroeder
 */

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "cmd.h"
#include "console.h"
#include "log.h"
#include "module.h"
#include "ttys.h"

////////////////////////////////////////////////////////////////////////////////
// Private (static) function declarations
////////////////////////////////////////////////////////////////////////////////

static int32_t cmd_main_status();
static int32_t cmd_main_hello();

////////////////////////////////////////////////////////////////////////////////
// Private (static) variables
////////////////////////////////////////////////////////////////////////////////

static int32_t log_level = LOG_DEFAULT;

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

static struct cmd_client_info cmd_info = {
    .name = "main",
    .num_cmds = 2,
    .cmds = cmds,
    .log_level_ptr = &log_level,
};

////////////////////////////////////////////////////////////////////////////////
// Public (global) functions
////////////////////////////////////////////////////////////////////////////////

/*
 * @brief Main application function.
 */
void app_main(void)
{
    struct console_cfg console_cfg;
    struct ttys_cfg ttys_cfg;

    printc("Starting simplified command system\n");

    // Initialize modules
    ttys_get_def_cfg(TTYS_INSTANCE_UART2, &ttys_cfg);
    ttys_init(TTYS_INSTANCE_UART2, &ttys_cfg);
    
    cmd_init(NULL);
    
    console_get_def_cfg(&console_cfg);
    console_init(&console_cfg);

    // Start modules
    ttys_start(TTYS_INSTANCE_UART2);
    cmd_register(&cmd_info);

    printc("Type 'help' to see available commands\n");

    // Main loop
    while (1) {
        console_run();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Private (static) functions
////////////////////////////////////////////////////////////////////////////////

/*
 * @brief Console command function for "main status".
 */
static int32_t cmd_main_status(int32_t argc, const char** argv)
{
    if (argc > 3) {
        printc("Usage: main status [clear]\n");
        return MOD_ERR_BAD_CMD;
    }

    if (argc == 3 && strcasecmp(argv[2], "clear") == 0) {
        printc("Status cleared\n");
    } else {
        printc("Main module is running\n");
    }

    return 0;
}

/*
 * @brief Console command function for "main hello".
 */
static int32_t cmd_main_hello(int32_t argc, const char** argv)
{
    if (argc > 3) {
        printc("Usage: main hello [name]\n");
        return MOD_ERR_BAD_CMD;
    }

    if (argc == 3) {
        printc("Hello, %s!\n", argv[2]);
    } else {
        printc("Hello, World!\n");
    }

    return 0;
}
