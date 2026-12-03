### Resources
- https://github.com/mit-pdos/xv6-riscv/tree/riscv
- https://pdos.csail.mit.edu/6.828/2023/xv6/book-riscv-rev3.pdf
- Book is also available [here](book-riscv-rev3.pdf)

### What is the purpose of an operating system?
- There's a few competing roles:
    - Allow a computer's resources to be shared amongst many programs or even users.
    - Provide a useful set of services to those programs
    - Manage and abstract talking to low-level hardware
    - Allow programs to interact

### What services are implemented by the kernel?
- Services are implemented as system calls
- We "trap" into kernel, execute kernel code and return back to our process once we're finished.
- Thus we are constantly alternating between user space and kernel space

### Plasticity of software
- I used to assume that computers were nearly entirely plastic
- "We don't have a stack because we *need* one, but because its a useful abstraction"
    - This isn't true! The OS and CPU are coupled and unless you want to implement things in a tortured way, you have to use the CPUs features as intended.
    - Similarly, the CPU must support the requirements of an OS.
    - There are many examples of this (e.g. system calls, supervisor mode, virtual memory and paging).

### Left of launch
- This OS is running under QEMU, which jumps into `0x80000000` to start execution.
- Real platforms have a much more involved process:
    - They have there many initial stages of bootloaders that choose where the kernel is eventually loaded
    - The bootloader will supply the kernel with a device tree (ARM, RISC-V) or a ACPI/UEFI memory map (x86-64) that describes where key resources are in memory.

### Traps
- A trap is any event that makes the CPU stop what it's doing and jump to a handler.
- We deal with two kinds:
    - Exceptions, which are sychronous and caused by the currently executing instruction. This is something like an invalid instruction, invalid address, page fault or even a `ecall`/`syscall` (for RISC-V or x86-64 respectively).
    - Interrupts, which are asynchronous and caused by something external, like a timer, another CPU or an external device.
- To allow software to deal with a trap, the hardware will place relevant information into some registers and jump to a software-defined trap-handler address.

