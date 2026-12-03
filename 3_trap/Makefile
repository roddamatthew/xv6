all:
	riscv64-unknown-elf-gcc -march=rv64imac -mabi=lp64 -mcmodel=medany \
	-ffreestanding -nostdlib -O2 -T linker.ld entry.S trap.S trap.c utils.c kernel.c -o kernel.elf

run:
	qemu-system-riscv64 -machine virt -nographic -bios none -kernel kernel.elf

clean:
	rm *.elf