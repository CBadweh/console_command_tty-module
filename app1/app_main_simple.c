/*
 * @brief Simplified main application file for learning command module
 *
 * This file is a simplified version that only includes the essential modules
 * needed to understand the command system: cmd, console, ttys, and log.
 *
 * MIT License
 * 
 * Copyright (c) 2021 Eugene R Schroeder
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "cmd.h"
#include "console.h"
#include "example.h"
#include "log.h"
#include "module.h"
#include "ttys.h"

////////////////////////////////////////////////////////////////////////////////
// Common macros
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////////////////////////

enum main_u16_pms {
    CNT_INIT_ERR,
    CNT_START_ERR,
    CNT_RUN_ERR,

    NUM_U16_PMS
};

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

static uint16_t cnts_u16[NUM_U16_PMS];

static const char* cnts_u16_names[NUM_U16_PMS] = {
    "init err",
    "start err",
    "run err",
};

static struct cmd_client_info cmd_info = {
    .name = "main",
    .num_cmds = ARRAY_SIZE(cmds),
    .cmds = cmds,
    .log_level_ptr = &log_level,
    .num_u16_pms = NUM_U16_PMS,
    .u16_pms = cnts_u16,
    .u16_pm_names = cnts_u16_names,
};

////////////////////////////////////////////////////////////////////////////////
// Public (global) variables and externs
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Public (global) functions
////////////////////////////////////////////////////////////////////////////////

/*
 * @brief Main application function.
 *
 * This function initializes and starts the various modules and then runs
 * the super loop.
 */
void app_main(void)
{
    int32_t result;
    struct console_cfg console_cfg;
    struct ttys_cfg ttys_cfg;

    printc("Init: Starting simplified command system\n");

    //
    // Initialize modules.
    //

    result = log_init();
    if (result < 0) {
        printc("log_init error %d\n", result);
        INC_SAT_U16(cnts_u16[CNT_INIT_ERR]);
    }

    result = ttys_get_def_cfg(TTYS_INSTANCE_UART2, &ttys_cfg);
    if (result < 0) {
        log_error("ttys_get_def_cfg error %d\n", result);
        INC_SAT_U16(cnts_u16[CNT_INIT_ERR]);
    } else {
        result = ttys_init(TTYS_INSTANCE_UART2, &ttys_cfg);
        if (result < 0) {
            log_error("ttys_init UART2 error %d\n", result);
            INC_SAT_U16(cnts_u16[CNT_INIT_ERR]);
        }
    }

    result = cmd_init(NULL);
    if (result < 0) {
        log_error("cmd_init error %d\n", result);
        INC_SAT_U16(cnts_u16[CNT_INIT_ERR]);
    }

    result = console_get_def_cfg(&console_cfg);
    if (result < 0) {
        log_error("console_get_def_cfg error %d\n", result);
        INC_SAT_U16(cnts_u16[CNT_INIT_ERR]);
    } else {
            result = console_init(&console_cfg);
    if (result < 0) {
        log_error("console_init error %d\n", result);
        INC_SAT_U16(cnts_u16[CNT_INIT_ERR]);
    }

    result = example_init();
    if (result < 0) {
        log_error("example_init error %d\n", result);
        INC_SAT_U16(cnts_u16[CNT_INIT_ERR]);
    }
    }

    //
    // Start modules.
    //

    printc("Init: Start modules\n");

    result = ttys_start(TTYS_INSTANCE_UART2);
    if (result < 0) {
        log_error("ttys_start UART2 error %d\n", result);
        INC_SAT_U16(cnts_u16[CNT_START_ERR]);
    }

    result = cmd_register(&cmd_info);
    if (result < 0) {
        log_error("main: cmd_register error %d\n", result);
        INC_SAT_U16(cnts_u16[CNT_START_ERR]);
    }

    result = example_start();
    if (result < 0) {
        log_error("example_start error %d\n", result);
        INC_SAT_U16(cnts_u16[CNT_START_ERR]);
    }

    //
    // In the super loop invoke the run API on modules that use it.
    //

    printc("Init: Enter super loop\n");
    printc("Type 'help' to see available commands\n");

    while (1)
    {
        result = console_run();
        if (result < 0)
            INC_SAT_U16(cnts_u16[CNT_RUN_ERR]);

        result = example_run();
        if (result < 0)
            INC_SAT_U16(cnts_u16[CNT_RUN_ERR]);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Private (static) functions
////////////////////////////////////////////////////////////////////////////////

/*
 * @brief Console command function for "main status".
 *
 * @param[in] argc Number of arguments, including "main"
 * @param[in] argv Argument values, including "main"
 *
 * @return 0 for success, else a "MOD_ERR" value. See code for details.
 *
 * Command usage: main status [clear]
 */
static int32_t cmd_main_status(int32_t argc, const char** argv)
{
    bool clear = false;
    bool bad_arg = false;

    if (argc > 3) {
        bad_arg = true;
    } else if (argc == 3) {
        if (strcasecmp(argv[2], "clear") == 0) {
            clear = true;
        } else {
            bad_arg = true;
        }
    }

    if (bad_arg) {
        printc("Usage: main status [clear]\n");
        return MOD_ERR_BAD_CMD;
    }

    if (clear) {
        printc("Clearing main counters\n");
        memset(cnts_u16, 0, sizeof(cnts_u16));
    } else {
        printc("Main status:\n");
        printc("  Init errors: %d\n", cnts_u16[CNT_INIT_ERR]);
        printc("  Start errors: %d\n", cnts_u16[CNT_START_ERR]);
        printc("  Run errors: %d\n", cnts_u16[CNT_RUN_ERR]);
    }

    return 0;
}

/*
 * @brief Console command function for "main hello".
 *
 * @param[in] argc Number of arguments, including "main"
 * @param[in] argv Argument values, including "main"
 *
 * @return 0 for success, else a "MOD_ERR" value. See code for details.
 *
 * Command usage: main hello [name]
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
