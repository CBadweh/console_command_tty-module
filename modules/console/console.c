/*
 * @brief Ultra-simplified console module for learning command system
 *
 * This module shows only the essential parts needed to understand how
 * console input is processed and passed to the command module.
 *
 * MIT License
 * 
 * Copyright (c) 2021 Eugene R Schroeder
 */

#include <ctype.h>
#include <stdbool.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "cmd.h"
#include "config.h"
#include "console.h"
#include "log.h"
#include "module.h"
#include "ttys.h"

////////////////////////////////////////////////////////////////////////////////
// Common macros
////////////////////////////////////////////////////////////////////////////////

#define CONSOLE_DFLT_TTYS_INSTANCE \
    CONCAT_X_TOKEN(TTYS_INSTANCE_UART, CONFIG_CONSOLE_DFLT_TTYS_INSTANCE)

#define PROMPT "> "

////////////////////////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////////////////////////

#define CONSOLE_CMD_BFR_SIZE 80

struct console_state {
    struct console_cfg cfg;
    char cmd_bfr[CONSOLE_CMD_BFR_SIZE];
    uint16_t num_cmd_bfr_chars;
    bool first_run_done;
};

////////////////////////////////////////////////////////////////////////////////
// Private (static) variables
////////////////////////////////////////////////////////////////////////////////

static struct console_state state = {
    .cfg.ttys_instance_id = CONSOLE_DFLT_TTYS_INSTANCE,
};

////////////////////////////////////////////////////////////////////////////////
// Public (global) functions
////////////////////////////////////////////////////////////////////////////////

/*
 * @brief Get default console configuration.
 */
int32_t console_get_def_cfg(struct console_cfg* cfg)
{
    memset(cfg, 0, sizeof(*cfg));
    cfg->ttys_instance_id = CONSOLE_DFLT_TTYS_INSTANCE;
    return 0;
}

/*
 * @brief Initialize console module.
 */
int32_t console_init(struct console_cfg* cfg)
{
    memset(&state, 0, sizeof(state));
    state.cfg = *cfg;
    return 0;
}

/*
 * @brief Run console - process user input and execute commands.
 */
int32_t console_run(void)
{
    char c;
    
    if (!state.first_run_done) {
        state.first_run_done = true;
        printc("%s", PROMPT);
    }
            
    while (ttys_getc(state.cfg.ttys_instance_id, &c)) {

        // Handle completed command line
        if (c == '\n' || c == '\r') {
            state.cmd_bfr[state.num_cmd_bfr_chars] = '\0';
            printc("\n");
            cmd_execute(state.cmd_bfr);
            state.num_cmd_bfr_chars = 0;
            printc("%s", PROMPT);
            continue;
        }

        // Handle backspace
        if (c == '\b' || c == '\x7f') {
            if (state.num_cmd_bfr_chars > 0) {
                printc("\b \b");
                state.num_cmd_bfr_chars--;
            }
            continue;
        }

        // Echo printable characters
        if (isprint(c)) {
            if (state.num_cmd_bfr_chars < (CONSOLE_CMD_BFR_SIZE-1)) {
                state.cmd_bfr[state.num_cmd_bfr_chars++] = c;
                printc("%c", c);
            }
            continue;
        }
    }
    return 0;
}            

/*
 * @brief Print to console - safe to use in interrupts.
 */
int printc(const char* fmt, ...)
{
    va_list args;
    char buf[CONFIG_CONSOLE_PRINT_BUF_SIZE];
    int rc;
    int idx;

    va_start(args, fmt);
    rc = vsnprintf(buf, CONFIG_CONSOLE_PRINT_BUF_SIZE, fmt, args);
    va_end(args);
    
    for (idx = 0; idx < rc; idx++) {
        ttys_putc(state.cfg.ttys_instance_id, buf[idx]);
        if (buf[idx] == '\n') 
            ttys_putc(state.cfg.ttys_instance_id, '\r');
    }
    
    return rc;
}

/*
 * @brief vprintf for console - required by other modules.
 */
int vprintc(const char* fmt, va_list args)
{
    char buf[CONFIG_CONSOLE_PRINT_BUF_SIZE];
    int rc;
    int idx;

    rc = vsnprintf(buf, CONFIG_CONSOLE_PRINT_BUF_SIZE, fmt, args);
    
    for (idx = 0; idx < rc; idx++) {
        ttys_putc(state.cfg.ttys_instance_id, buf[idx]);
        if (buf[idx] == '\n') 
            ttys_putc(state.cfg.ttys_instance_id, '\r');
    }
    
    return rc;
}
