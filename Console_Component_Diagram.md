# Console Module UML Class Diagram

## Overview
This document contains a simple UML class diagram for the console module, showing the structs and their relationships.

## Console Module Class Diagram

```mermaid
classDiagram
    class console_cfg {
        +enum ttys_instance_id ttys_instance_id
    }
    
    class console_state {
        +console_cfg cfg
        +char cmd_bfr[80]
        +uint16_t num_cmd_bfr_chars
        +bool first_run_done
    }
    
    class TTYS_Module {
        +ttys_getc()
        +ttys_putc()
    }
    
    class Command_Module {
        +cmd_execute()
    }
    
    console_state --> console_cfg
    console_cfg --> TTYS_Module
    console_state --> Command_Module
```

## Struct Details

### console_cfg
- **Purpose**: Configuration structure for console module
- **Members**: 
  - `ttys_instance_id` - Which UART instance to use
- **Dependencies**: TTYS Module (for UART instance definition)

### console_state  
- **Purpose**: Runtime state structure for console module
- **Members**:
  - `cfg` - Configuration (console_cfg)
  - `cmd_bfr[80]` - Command input buffer
  - `num_cmd_bfr_chars` - Number of characters in buffer
  - `first_run_done` - First run flag
- **Dependencies**: 
  - console_cfg (contains configuration)
  - Command Module (for command execution)

## Key Relationships

1. **console_state contains console_cfg** - State includes configuration
2. **console_cfg depends on TTYS** - Uses TTYS instance ID
3. **console_state depends on Command Module** - Executes commands
