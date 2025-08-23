/*
 * @brief Ultra-simplified command module for learning
 *
 * This module shows only the essential parts needed to understand how
 * commands are parsed and executed. All complex features removed.
 *
 * MIT License
 * 
 * Copyright (c) 2021 Eugene R Schroeder
 */

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cmd.h"
#include "console.h"
#include "module.h"

////////////////////////////////////////////////////////////////////////////////
// Common macros
////////////////////////////////////////////////////////////////////////////////

#define MAX_CMD_TOKENS 10

////////////////////////////////////////////////////////////////////////////////
// Private (static) variables
////////////////////////////////////////////////////////////////////////////////

// Client info array
static const struct cmd_client_info* client_info[CMD_MAX_CLIENTS];

////////////////////////////////////////////////////////////////////////////////
// Public (global) functions
////////////////////////////////////////////////////////////////////////////////

/*
 * @brief Initialize command module.
 */
int32_t cmd_init(struct cmd_cfg* cfg)
{
    memset(client_info, 0, sizeof(client_info));
    return 0;
}

/*
 * @brief Register a client with commands.
 */
int32_t cmd_register(const struct cmd_client_info* _client_info)
{
    int32_t idx;

    for (idx = 0; idx < CMD_MAX_CLIENTS; idx++) {
        if (client_info[idx] == NULL) {
            client_info[idx] = _client_info;
            return 0;
        }
    }
    return MOD_ERR_RESOURCE;
}

/*
 * @brief Execute a command line.
 */
int32_t cmd_execute(char* bfr)
{
    int32_t num_tokens = 0;
    const char* tokens[MAX_CMD_TOKENS];
    char* p = bfr;
    int32_t idx;
    int32_t idx2;
    const struct cmd_client_info* ci;
    const struct cmd_cmd_info* cci;

    // Tokenize the command line
    while (1) {
        // Find start of token
        while (*p && isspace((unsigned char)*p))
            p++;
        if (*p == '\0') {
            break;
        } else {
            if (num_tokens >= MAX_CMD_TOKENS) {
                printc("Too many tokens\n");
                return MOD_ERR_BAD_CMD;
            }
            // Record pointer to token and find its end
            tokens[num_tokens++] = p;
            while (*p && !isspace((unsigned char)*p))
                p++;
            if (*p) {
                *p++ = '\0';
            } else {
                break;
            }
        }
    }

    // If no tokens, nothing to do
    if (num_tokens == 0)
        return 0;

    // Handle top-level help.
    if (strcasecmp("help", tokens[0]) == 0 ||
        strcasecmp("?", tokens[0]) == 0) {
        for (idx = 0;
             idx < CMD_MAX_CLIENTS && client_info[idx] != NULL;
             idx++) {
            ci = client_info[idx];
            if (ci->num_cmds == 0)
                continue;
            printc("%s (", ci->name);
            for (idx2 = 0; idx2 < ci->num_cmds; idx2++) {
                cci = &ci->cmds[idx2];
                printc("%s%s", idx2 == 0 ? "" : ", ", cci->name);
            }
            printc(")\n");
        }
        return 0;
    }

    // Find and execute the command.
    for (idx = 0;
         idx < CMD_MAX_CLIENTS && client_info[idx] != NULL;
         idx++) {
        ci = client_info[idx];
        if (strcasecmp(tokens[0], ci->name) != 0)
            continue;

        // If there is no command, treat it as help.
        if (num_tokens == 1)
            tokens[1] = "?";

        // Handle help command directly.
        if (strcasecmp(tokens[1], "help") == 0 ||
            strcasecmp(tokens[1], "?") == 0) {
            for (idx2 = 0; idx2 < ci->num_cmds; idx2++) {
                cci = &ci->cmds[idx2];
                printc("%s %s: %s\n", ci->name, cci->name, cci->help);
            }
            return 0;
        }

        // Find and execute the specific command
        for (idx2 = 0; idx2 < ci->num_cmds; idx2++) {
            if (strcasecmp(tokens[1], ci->cmds[idx2].name) == 0) {
                ci->cmds[idx2].func(num_tokens, tokens);
                return 0;
            }
        }
        printc("No such command (%s %s)\n", tokens[0], tokens[1]);
        return MOD_ERR_BAD_CMD;
    }
    
    printc("No such command (%s)\n", tokens[0]);
    return MOD_ERR_BAD_CMD;
}

/*
 * @brief Complex argument parser - required by other modules.
 */
int32_t cmd_parse_args(int32_t argc, const char** argv, const char* fmt,
                       struct cmd_arg_val* arg_vals)
{
    int32_t arg_cnt = 0;
    char* endptr;
    bool opt_args = false;
    bool allow_extra_args = false;

    while (*fmt) {
        if (*fmt == '[') {
            opt_args = true;
            fmt++;
            continue;
        }
        if (*fmt == ']') {
            fmt++;
            continue;
        }
        if (*fmt == '+') {
            allow_extra_args = true;
            fmt++;
            continue;
        }
        if (arg_cnt >= argc) {
            if (opt_args) {
                return arg_cnt;
            }
            printc("Insufficient arguments\n");
            return MOD_ERR_BAD_CMD;
        }

        // These error conditions should not occur, but we check them for
        // safety.
        if (*argv == NULL || **argv == '\0') {
            printc("Invalid empty arguments\n");
            return MOD_ERR_BAD_CMD;
        }

        switch (*fmt) {
            case 'i':
                arg_vals->val.i = strtol(*argv, &endptr, 0);
                if (*endptr) {
                    printc("Argument '%s' not a valid integer\n", *argv);
                    return MOD_ERR_ARG;
                }
                break;
            case 'u':
                arg_vals->val.u = strtoul(*argv, &endptr, 0);
                if (*endptr) {
                    printc("Argument '%s' not a valid unsigned integer\n", *argv);
                    return MOD_ERR_ARG;
                }
                break;
            case 'p':
                arg_vals->val.p = (void*)strtoul(*argv, &endptr, 16);
                if (*endptr) {
                    printc("Argument '%s' not a valid pointer\n", *argv);
                    return MOD_ERR_ARG;
                }
                break;
            case 's':
                arg_vals->val.s = *argv;
                break;
            default:
                printc("Bad argument format '%c'\n", *fmt);
                return MOD_ERR_ARG;
        }
        arg_vals->type = *fmt;
        arg_vals++;
        arg_cnt++;
        argv++;
        fmt++;
        opt_args = false;
    }
    if (arg_cnt < argc && (!allow_extra_args)) {
        printc("Too many arguments\n");
        return MOD_ERR_BAD_CMD;
    }
    return arg_cnt;
}
