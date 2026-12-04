CC		= riscv64-unknown-elf-gcc
CFLAGS	= -march=rv64imac_zicsr_zifencei -mabi=lp64 -mcmodel=medany -ffreestanding -O2 \
			-Wall -Wextra -Iinclude -MMD -MP
LDFLAGS = -T linker.ld -nostdlib

SRCS_C 	= $(shell find kernel arch drivers -name '*.c')
SRCS_S 	= $(shell find kernel arch drivers -name '*.S')
OBJS	= $(SRCS_C:%.c=build/%.o) $(SRCS_S:%.S=build/%.o)

build/kernel.elf: $(OBJS) linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@

build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: %.S
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run: build/kernel.elf
	qemu-system-riscv64 -machine virt -nographic -bios none -kernel $<

clean:
	rm -rf build

-include $(OBJS:.o=.d)