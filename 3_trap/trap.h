#pragma once

struct trap_frame {
    unsigned long regs[32];
};

void install_mtvec();
void trap_handler(struct trap_frame* tf);