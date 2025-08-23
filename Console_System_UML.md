# Console System UML Class Diagram

## Mermaid UML Code

```mermaid
classDiagram
    class console_cfg {
        +enum ttys_instance_id ttys_instance_id
        +console_get_def_cfg(cfg)
        +console_init(cfg)
        +console_run()
    }

    class console_state {
        +struct console_cfg cfg
        +char cmd_bfr[80]
        +uint16_t num_cmd_bfr_chars
        +bool first_run_done
    }

    class cmd_cfg {
        +cmd_init(cfg)
        +cmd_register(client_info)
        +cmd_execute(bfr)
        +cmd_parse_args(argc, argv, fmt, arg_vals)
    }

    class cmd_cmd_info {
        +const char* name
        +cmd_func func
        +const char* help
    }

    class cmd_client_info {
        +const char* name
        +int32_t num_cmds
        +struct cmd_cmd_info* cmds
        +int32_t* log_level_ptr
        +int32_t num_u16_pms
        +uint16_t* u16_pms
        +const char** u16_pm_names
    }

    class cmd_arg_val {
        +char type
        +void* p
        +uint8_t* p8
        +uint16_t* p16
        +uint32_t* p32
        +int32_t i
        +uint32_t u
        +const char* s
    }

    class ttys_cfg {
        +bool create_stream
        +bool send_cr_after_nl
        +ttys_get_def_cfg(instance_id, cfg)
        +ttys_init(instance_id, cfg)
        +ttys_start(instance_id)
        +ttys_putc(instance_id, c)
        +ttys_getc(instance_id, c)
    }

    class ttys_state {
        +struct ttys_cfg cfg
        +FILE* stream
        +int fd
        +USART_TypeDef* uart_reg_base
        +uint16_t rx_buf_get_idx
        +uint16_t rx_buf_put_idx
        +uint16_t tx_buf_get_idx
        +uint16_t tx_buf_put_idx
        +char tx_buf[TTYS_TX_BUF_SIZE]
        +char rx_buf[TTYS_RX_BUF_SIZE]
    }

    %% Relationships
    console_state --> console_cfg : contains
    console_state --> ttys_state : uses for I/O
    cmd_client_info --> cmd_cmd_info : contains array of
    cmd_cmd_info --> cmd_arg_val : uses for parsing
    ttys_state --> ttys_cfg : contains

    %% Module dependencies
    console_cfg --> ttys_cfg : depends on
    cmd_cfg --> cmd_client_info : manages
    cmd_cfg --> cmd_cmd_info : manages

    %% Static instances
    note for console_state "static struct console_state state"
    note for ttys_state "static struct ttys_state ttys_states[]"
    note for cmd_client_info "static struct cmd_client_info* client_info[]"
```

## Description

This UML class diagram shows the relationships between the main structures in the console system:

### Key Relationships:
- **console_state** contains a **console_cfg** and uses **ttys_state** for I/O
- **cmd_client_info** contains arrays of **cmd_cmd_info** structures
- **ttys_state** contains a **ttys_cfg** configuration
- All modules depend on the ttys module for UART communication

### Static Instances:
- `static struct console_state state` - Main console state
- `static struct ttys_state ttys_states[]` - Array of UART instances
- `static struct cmd_client_info* client_info[]` - Array of registered command clients

### Usage:
Copy the Mermaid code above into any Mermaid-compatible viewer (GitHub, GitLab, or online Mermaid editors) to generate the visual diagram.
