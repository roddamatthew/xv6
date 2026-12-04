### `3_trap`
- Adding exception/interrupt handlers
- The address of your trap handler must be put in `mtvec`
    - Our trap handler pushes all the general purpose registers to the stack
    - Then it calls into a more fully functional `trap_handler` that can operate on that state
- This is how system calls work!
- But also how bad exceptions (e.g. invalid instructions) and interrupts (e.g. timers that we'll use to build up a scheduler later).