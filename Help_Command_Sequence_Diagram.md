# Help Command Function Call Sequence Diagram

## Overview
This document contains a UML sequence diagram showing all function calls that occur when a user enters "help" in the terminal.

## Help Command Sequence Diagram

```mermaid
sequenceDiagram
    participant User
    participant Console as console_run()
    participant TTYS as ttys_getc()
    participant CMD as cmd_execute()
    participant PrintC as printc()
    participant TTYSOut as ttys_putc()
    participant UART as UART Hardware

    Note over User,UART: User types "help" + Enter

    loop For each character
        Console->>TTYS: ttys_getc(instance_id, &c)
        TTYS->>Console: return character
        Note over Console: Store in cmd_bfr[80]
    end

    Note over Console: When Enter pressed
    Console->>CMD: cmd_execute("help")
    
    Note over CMD: Tokenize input
    Note over CMD: tokens[0] = "help"
    
    Note over CMD: Check for help command
    Note over CMD: Found "help" - execute help logic
    
    Note over CMD: Loop through registered clients
    
    Note over CMD: Process TTYS client
    CMD->>PrintC: printc("ttys (")
    PrintC->>TTYSOut: ttys_putc('t')
    TTYSOut->>UART: Send 't'
    PrintC->>TTYSOut: ttys_putc('t')
    TTYSOut->>UART: Send 't'
    PrintC->>TTYSOut: ttys_putc('y')
    TTYSOut->>UART: Send 'y'
    PrintC->>TTYSOut: ttys_putc('s')
    TTYSOut->>UART: Send 's'
    PrintC->>TTYSOut: ttys_putc(' ')
    TTYSOut->>UART: Send ' '
    PrintC->>TTYSOut: ttys_putc('(')
    TTYSOut->>UART: Send '('
    
    Note over CMD: Loop through TTYS commands
    PrintC->>TTYSOut: ttys_putc('s')
    TTYSOut->>UART: Send 's'
    PrintC->>TTYSOut: ttys_putc('t')
    TTYSOut->>UART: Send 't'
    PrintC->>TTYSOut: ttys_putc('a')
    TTYSOut->>UART: Send 'a'
    PrintC->>TTYSOut: ttys_putc('t')
    TTYSOut->>UART: Send 't'
    PrintC->>TTYSOut: ttys_putc('u')
    TTYSOut->>UART: Send 'u'
    PrintC->>TTYSOut: ttys_putc('s')
    TTYSOut->>UART: Send 's'
    
    PrintC->>TTYSOut: ttys_putc(',')
    TTYSOut->>UART: Send ','
    PrintC->>TTYSOut: ttys_putc(' ')
    TTYSOut->>UART: Send ' '
    
    PrintC->>TTYSOut: ttys_putc('t')
    TTYSOut->>UART: Send 't'
    PrintC->>TTYSOut: ttys_putc('e')
    TTYSOut->>UART: Send 'e'
    PrintC->>TTYSOut: ttys_putc('s')
    TTYSOut->>UART: Send 's'
    PrintC->>TTYSOut: ttys_putc('t')
    TTYSOut->>UART: Send 't'
    
    PrintC->>TTYSOut: ttys_putc(',')
    TTYSOut->>UART: Send ','
    PrintC->>TTYSOut: ttys_putc(' ')
    TTYSOut->>UART: Send ' '
    
    PrintC->>TTYSOut: ttys_putc('l')
    TTYSOut->>UART: Send 'l'
    PrintC->>TTYSOut: ttys_putc('o')
    TTYSOut->>UART: Send 'o'
    PrintC->>TTYSOut: ttys_putc('g')
    TTYSOut->>UART: Send 'g'
    
    PrintC->>TTYSOut: ttys_putc(',')
    TTYSOut->>UART: Send ','
    PrintC->>TTYSOut: ttys_putc(' ')
    TTYSOut->>UART: Send ' '
    
    PrintC->>TTYSOut: ttys_putc('p')
    TTYSOut->>UART: Send 'p'
    PrintC->>TTYSOut: ttys_putc('m')
    TTYSOut->>UART: Send 'm'
    
    PrintC->>TTYSOut: ttys_putc(')')
    TTYSOut->>UART: Send ')'
    PrintC->>TTYSOut: ttys_putc('\n')
    TTYSOut->>UART: Send '\n'
    PrintC->>TTYSOut: ttys_putc('\r')
    TTYSOut->>UART: Send '\r'
    
    Note over CMD: Process MAIN client
    CMD->>PrintC: printc("main (")
    PrintC->>TTYSOut: ttys_putc('m')
    TTYSOut->>UART: Send 'm'
    PrintC->>TTYSOut: ttys_putc('a')
    TTYSOut->>UART: Send 'a'
    PrintC->>TTYSOut: ttys_putc('i')
    TTYSOut->>UART: Send 'i'
    PrintC->>TTYSOut: ttys_putc('n')
    TTYSOut->>UART: Send 'n'
    PrintC->>TTYSOut: ttys_putc(' ')
    TTYSOut->>UART: Send ' '
    PrintC->>TTYSOut: ttys_putc('(')
    TTYSOut->>UART: Send '('
    
    Note over CMD: Loop through MAIN commands
    PrintC->>TTYSOut: ttys_putc('s')
    TTYSOut->>UART: Send 's'
    PrintC->>TTYSOut: ttys_putc('t')
    TTYSOut->>UART: Send 't'
    PrintC->>TTYSOut: ttys_putc('a')
    TTYSOut->>UART: Send 'a'
    PrintC->>TTYSOut: ttys_putc('t')
    TTYSOut->>UART: Send 't'
    PrintC->>TTYSOut: ttys_putc('u')
    TTYSOut->>UART: Send 'u'
    PrintC->>TTYSOut: ttys_putc('s')
    TTYSOut->>UART: Send 's'
    
    PrintC->>TTYSOut: ttys_putc(',')
    TTYSOut->>UART: Send ','
    PrintC->>TTYSOut: ttys_putc(' ')
    TTYSOut->>UART: Send ' '
    
    PrintC->>TTYSOut: ttys_putc('h')
    TTYSOut->>UART: Send 'h'
    PrintC->>TTYSOut: ttys_putc('e')
    TTYSOut->>UART: Send 'e'
    PrintC->>TTYSOut: ttys_putc('l')
    TTYSOut->>UART: Send 'l'
    PrintC->>TTYSOut: ttys_putc('l')
    TTYSOut->>UART: Send 'l'
    PrintC->>TTYSOut: ttys_putc('o')
    TTYSOut->>UART: Send 'o'
    
    PrintC->>TTYSOut: ttys_putc(',')
    TTYSOut->>UART: Send ','
    PrintC->>TTYSOut: ttys_putc(' ')
    TTYSOut->>UART: Send ' '
    
    PrintC->>TTYSOut: ttys_putc('l')
    TTYSOut->>UART: Send 'l'
    PrintC->>TTYSOut: ttys_putc('o')
    TTYSOut->>UART: Send 'o'
    PrintC->>TTYSOut: ttys_putc('g')
    TTYSOut->>UART: Send 'g'
    
    PrintC->>TTYSOut: ttys_putc(')')
    TTYSOut->>UART: Send ')'
    PrintC->>TTYSOut: ttys_putc('\n')
    TTYSOut->>UART: Send '\n'
    PrintC->>TTYSOut: ttys_putc('\r')
    TTYSOut->>UART: Send '\r'
    
    Note over CMD: Print log levels
    CMD->>PrintC: printc("Log levels are: off, error, warning, info, debug, trace")
    Note over PrintC,TTYSOut: Output each character to UART
    
    PrintC->>TTYSOut: ttys_putc('\n')
    TTYSOut->>UART: Send '\n'
    PrintC->>TTYSOut: ttys_putc('\r')
    TTYSOut->>UART: Send '\r'
    
    CMD->>Console: return 0
    Console->>PrintC: printc("> ")
    PrintC->>TTYSOut: ttys_putc('>')
    TTYSOut->>UART: Send '>'
    PrintC->>TTYSOut: ttys_putc(' ')
    TTYSOut->>UART: Send ' '
    
    Note over Console: Continue waiting for input
```

## Function Call Summary

### **Input Processing:**
1. **`console_run()`** - Main input loop
2. **`ttys_getc()`** - Get each character from UART
3. **Buffer management** - Store in `cmd_bfr[80]`

### **Command Execution:**
4. **`cmd_execute("help")`** - Parse and execute command
5. **Tokenization** - Split input into tokens
6. **Command lookup** - Find "help" command

### **Help Processing:**
7. **Loop through clients** - Process each registered module
8. **`printc()`** - Output client names and commands
9. **`ttys_putc()`** - Send each character to UART

### **Output Generation:**
10. **Format strings** - Build help text
11. **Character output** - Send each character individually
12. **CR/LF handling** - Add carriage returns after newlines

## Expected Output
```
ttys (status, test, log, pm)
main (status, hello, log)

Log levels are: off, error, warning, info, debug, trace
>
```

## Key Insights

- **Character-by-character output** - Each character is sent individually via `ttys_putc()`
- **Multiple printc() calls** - Help text is built in multiple printc() calls
- **UART hardware interaction** - All output goes through UART hardware
- **Buffer management** - Input is buffered, output is streamed
- **Return to prompt** - Console returns to ">" prompt after help display

