### `4_mm`
- Adding in a really basic physical memory allocator
- It just uses a `free_list` that is added to and removed from by pushing/popping from the front
- O(1)
- None of the memory is initialized though, but that's normal for OS 