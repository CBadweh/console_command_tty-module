#ifndef COMMAND_TYPES_H
#define COMMAND_TYPES_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Maximum number of command clients that can be registered
#define MAX_CLIENTS 10

// Function signature for command handler functions
typedef int32_t (*cmd_func)(int32_t argc, const char** argv);

// Information about a single command
struct cmd_cmd_info {
    const char* name;        // Command name (e.g., "on", "off")
    cmd_func func;           // Function to call
    const char* help;        // Help text
};

// Information about a command client (module)
struct cmd_client_info {
    const char* name;        // Client name (e.g., "led", "motor")
    int32_t num_cmds;        // Number of commands
    const struct cmd_cmd_info* cmds;  // Array of commands
};

// Core command system functions
int32_t cmd_init(void);
int32_t cmd_register(const struct cmd_client_info* client_info);
int32_t cmd_execute(const char* command_line);
void cmd_list_all(void);

// Helper functions
void print_help(const char* client_name);
int32_t parse_command(const char* input, char** tokens, int32_t max_tokens);

#endif // COMMAND_TYPES_H
