#include "include/command_types.h"
#include <stdlib.h>
 
// External registration functions from examples
void register_led_commands(void);
void register_motor_commands(void);

// Simple console simulation
void run_console(void)
{
    char input[256];
    
    printf("\n=== Command Registration Sandbox ===\n");
    printf("Type 'help' to see available commands\n");
    printf("Type 'quit' to exit\n");
    printf("======================================\n\n");
    
    while (1) {
        printf("> ");
        fflush(stdout);
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        // Remove newline
        input[strcspn(input, "\n")] = 0;
        
        // Check for quit
        if (strcmp(input, "quit") == 0 || strcmp(input, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }
        
        // Skip empty input
        if (strlen(input) == 0) {
            continue;
        }
        
        // Execute command
        cmd_execute(input);
        printf("\n");
    }
}

int main(void)
{
    printf("Initializing Command Registration Sandbox...\n");
    
    // Step 1: Initialize command system
    cmd_init();
    
    // Step 2: Register command modules
    printf("\nRegistering command modules...\n");
    register_led_commands();
    register_motor_commands();
    
    printf("\nAll modules registered!\n");
    
    // Step 3: Run the console
    run_console();
    
    return 0;
}

/*
=== How to Use This Sandbox ===

1. Compile and run:
   gcc -o sandbox main.c src/command_system.c examples/led_example.c examples/motor_example.c
   ./sandbox

2. Try these commands:
   > help                    # Show all commands
   > led on                  # Turn LED on
   > led off                 # Turn LED off
   > led blink               # Blink 3 times (default)
   > led blink 5             # Blink 5 times
   > motor start             # Start motor at 50% speed
   > motor start 75          # Start motor at 75% speed
   > motor direction forward # Set direction
   > motor info              # Get motor info
   > help led                # Show LED commands only
   > help motor              # Show motor commands only
   > quit                    # Exit

3. Explore the code:
   - See how commands are defined in examples/
   - See how the command system works in src/
   - Try adding your own commands!

4. Key Learning Points:
   - Each module (led, motor) is a "client"
   - Each client has multiple commands
   - Commands are registered with the system
   - Users type: <client> <command> [arguments]

=== Architecture ===

main.c
├── Initializes command system
├── Registers LED commands
├── Registers motor commands
└── Runs console loop

Command System (src/command_system.c)
├── Stores registered clients
├── Parses user input
├── Finds matching commands
└── Executes functions

LED Module (examples/led_example.c)
├── Defines LED functions
├── Creates command array
├── Creates client structure
└── Registers with system

Motor Module (examples/motor_example.c)
├── Defines motor functions
├── Creates command array
├── Creates client structure
└── Registers with system
*/
