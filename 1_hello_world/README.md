### `1_hello_world`
- This is a really minimal bootable "kernel"
- QEMU enters at `0x80000000`, so we stick our `entry.S` method there
    - It calls `kmain()` with only the first CPU