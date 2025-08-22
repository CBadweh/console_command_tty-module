/*
 * @brief Example module for learning command system.
 *
 * This module demonstrates how to create a simple client that registers
 * commands with the command module. It provides basic example commands
 * that show different patterns for command handling.
 *
 * The following console commands are provided:
 * > example status
 * > example echo <message>
 * > example add <num1> <num2>
 * > example count
 * > example count reset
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

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cmd.h"
#include "console.h"
#include "log.h"
#include "module.h"

#include "example.h"

////////////////////////////////////////////////////////////////////////////////
// Common macros
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Private (static) function declarations
////////////////////////////////////////////////////////////////////////////////

static int32_t cmd_example_status(int32_t argc, const char** argv);
static int32_t cmd_example_echo(int32_t argc, const char** argv);
static int32_t cmd_example_add(int32_t argc, const char** argv);
static int32_t cmd_example_count(int32_t argc, const char** argv);

////////////////////////////////////////////////////////////////////////////////
// Private (static) variables
////////////////////////////////////////////////////////////////////////////////

static int32_t log_level = LOG_DEFAULT;
static uint32_t call_count = 0;

static struct cmd_cmd_info cmds[] = {
    {
        .name = "status",
        .func = cmd_example_status,
        .help = "Get module status, usage: example status",
    },
    {
        .name = "echo",
        .func = cmd_example_echo,
        .help = "Echo a message, usage: example echo <message>",
    },
    {
        .name = "add",
        .func = cmd_example_add,
        .help = "Add two numbers, usage: example add <num1> <num2>",
    },
    {
        .name = "count",
        .func = cmd_example_count,
        .help = "Get or reset call counter, usage: example count [reset]",
    },
};

static struct cmd_client_info cmd_info = {
    .name = "example",
    .num_cmds = ARRAY_SIZE(cmds),
    .cmds = cmds,
    .log_level_ptr = &log_level,
};

////////////////////////////////////////////////////////////////////////////////
// Public (global) variables and externs
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Public (global) functions
////////////////////////////////////////////////////////////////////////////////

/*
 * @brief Initialize example module instance.
 *
 * @return 0 for success, else a "MOD_ERR" value. See code for details.
 *
 * This function initializes the example singleton module.
 */
int32_t example_init(void)
{
    log_debug("In example_init()\n");
    call_count = 0;
    return 0;
}

/*
 * @brief Start example module instance.
 *
 * @return 0 for success, else a "MOD_ERR" value. See code for details.
 *
 * This function starts the example singleton module, to enter normal operation.
 */
int32_t example_start(void)
{
    int32_t result;

    result = cmd_register(&cmd_info);
    if (result < 0) {
        log_error("example_start: cmd error %d\n", result);
        return MOD_ERR_RESOURCE;
    }
    return 0;
}

/*
 * @brief Run example module instance.
 *
 * @return 0 for success, else a "MOD_ERR" value. See code for details.
 *
 * @note This function should not block.
 *
 * This function runs the example singleton module, during normal operation.
 */
int32_t example_run(void)
{
    // This module doesn't need periodic processing
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Private (static) functions
////////////////////////////////////////////////////////////////////////////////

/*
 * @brief Console command function for "example status".
 *
 * @param[in] argc Number of arguments, including "example"
 * @param[in] argv Argument values, including "example"
 *
 * @return 0 for success, else a "MOD_ERR" value. See code for details.
 *
 * Command usage: example status
 */
static int32_t cmd_example_status(int32_t argc, const char** argv)
{
    call_count++;
    
    printc("Example module status:\n");
    printc("  Call count: %d\n", call_count);
    printc("  Log level: %d\n", log_level);
    printc("  Module is running\n");
    
    return 0;
}

/*
 * @brief Console command function for "example echo".
 *
 * @param[in] argc Number of arguments, including "example"
 * @param[in] argv Argument values, including "example"
 *
 * @return 0 for success, else a "MOD_ERR" value. See code for details.
 *
 * Command usage: example echo <message>
 */
static int32_t cmd_example_echo(int32_t argc, const char** argv)
{
    call_count++;
    
    if (argc < 3) {
        printc("Usage: example echo <message>\n");
        return MOD_ERR_BAD_CMD;
    }
    
    printc("Echo: %s\n", argv[2]);
    
    return 0;
}

/*
 * @brief Console command function for "example add".
 *
 * @param[in] argc Number of arguments, including "example"
 * @param[in] argv Argument values, including "example"
 *
 * @return 0 for success, else a "MOD_ERR" value. See code for details.
 *
 * Command usage: example add <num1> <num2>
 */
static int32_t cmd_example_add(int32_t argc, const char** argv)
{
    struct cmd_arg_val arg_vals[2];
    int32_t num1, num2, sum;
    
    call_count++;
    
    if (cmd_parse_args(argc-2, argv+2, "ii", arg_vals) != 2) {
        printc("Usage: example add <num1> <num2>\n");
        return MOD_ERR_BAD_CMD;
    }
    
    num1 = arg_vals[0].val.i;
    num2 = arg_vals[1].val.i;
    sum = num1 + num2;
    
    printc("%d + %d = %d\n", num1, num2, sum);
    
    return 0;
}

/*
 * @brief Console command function for "example count".
 *
 * @param[in] argc Number of arguments, including "example"
 * @param[in] argv Argument values, including "example"
 *
 * @return 0 for success, else a "MOD_ERR" value. See code for details.
 *
 * Command usage: example count [reset]
 */
static int32_t cmd_example_count(int32_t argc, const char** argv)
{
    call_count++;
    
    if (argc > 3) {
        printc("Usage: example count [reset]\n");
        return MOD_ERR_BAD_CMD;
    }
    
    if (argc == 3 && strcasecmp(argv[2], "reset") == 0) {
        call_count = 0;
        printc("Call counter reset to 0\n");
    } else {
        printc("Call counter: %d\n", call_count);
    }
    
    return 0;
}
