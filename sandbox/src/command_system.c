#include "../include/command_types.h"
 
// Storage for registered command clients
static const struct cmd_client_info* clients[MAX_CLIENTS];
static int32_t num_clients = 0;

// Initialize the command system
int32_t cmd_init(void)
{
    num_clients = 0;
    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients[i] = NULL;
    }
    printf("Command system initialized\n");
    return 0;
} 

// Register a command client
int32_t cmd_register(const struct cmd_client_info* client_info)
{
    if (num_clients >= MAX_CLIENTS) {
        printf("Error: Too many clients registered\n");
        return -1;
    }
    
    if (client_info == NULL) {
        printf("Error: NULL client info\n");
        return -1;
    }
    
    clients[num_clients] = client_info;
    num_clients++;
    
    printf("Registered client '%s' with %d commands\n", 
           client_info->name, client_info->num_cmds);
    return 0;
}

// Parse command line into tokens
int32_t parse_command(const char* input, char** tokens, int32_t max_tokens)
{
    static char buffer[256];
    strcpy(buffer, input);
    
    int32_t token_count = 0;
    char* token = strtok(buffer, " \t\n");
    
    while (token != NULL && token_count < max_tokens) {
        tokens[token_count] = token;
        token_count++;
        token = strtok(NULL, " \t\n");
    }
    
    return token_count;
}

// Execute a command
int32_t cmd_execute(const char* command_line)
{
    char* tokens[10];
    int32_t argc = parse_command(command_line, tokens, 10);
    
    if (argc == 0) {
        return 0; // Empty command
    }
    
    // Handle built-in commands
    if (strcmp(tokens[0], "help") == 0) {
        if (argc == 1) {
            cmd_list_all();
        } else {
            print_help(tokens[1]);
        }
        return 0;
    }
    
    // Find the client
    const char* client_name = tokens[0];
    for (int i = 0; i < num_clients; i++) {
        if (strcmp(clients[i]->name, client_name) == 0) {
            // Found the client, now find the command
            if (argc < 2) {
                printf("Usage: %s <command>\n", client_name);
                print_help(client_name);
                return -1;
            }
            
            const char* cmd_name = tokens[1];
            for (int j = 0; j < clients[i]->num_cmds; j++) {
                if (strcmp(clients[i]->cmds[j].name, cmd_name) == 0) {
                    // Found the command, execute it
                    return clients[i]->cmds[j].func(argc, (const char**)tokens);
                }
            }
            
            printf("Unknown command '%s' for client '%s'\n", cmd_name, client_name);
            print_help(client_name);
            return -1;
        }
    }
    
    printf("Unknown client '%s'\n", client_name);
    printf("Type 'help' to see available commands\n");
    return -1;
}

// List all registered commands
void cmd_list_all(void)
{
    printf("\n=== Available Commands ===\n");
    for (int i = 0; i < num_clients; i++) {
        printf("\n%s:\n", clients[i]->name);
        for (int j = 0; j < clients[i]->num_cmds; j++) {
            printf("  %s %s - %s\n", 
                   clients[i]->name,
                   clients[i]->cmds[j].name,
                   clients[i]->cmds[j].help);
        }
    }
    printf("\nBuilt-in commands:\n");
    printf("  help - Show this help\n");
    printf("  help <client> - Show help for specific client\n");
    printf("\n");
}

// Print help for a specific client
void print_help(const char* client_name)
{
    for (int i = 0; i < num_clients; i++) {
        if (strcmp(clients[i]->name, client_name) == 0) {
            printf("\n=== %s Commands ===\n", client_name);
            for (int j = 0; j < clients[i]->num_cmds; j++) {
                printf("  %s %s - %s\n", 
                       client_name,
                       clients[i]->cmds[j].name,
                       clients[i]->cmds[j].help);
            }
            printf("\n");
            return;
        }
    }
    printf("Client '%s' not found\n", client_name);
}
