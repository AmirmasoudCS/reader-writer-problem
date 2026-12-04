# reader-writer-problem
Implementation of reader writer problem in OS using Semaphore in C

## Problem Description

The Readers-Writers Problem is a synchronization problem in Operating Systems involving multiple processes accessing a shared resource.

There are two types of processes:

- **Readers:** Can access the shared resource simultaneously with other readers.
- **Writers:** Require exclusive access to the shared resource.

The synchronization must satisfy the following conditions:

1. Multiple readers can read simultaneously.
2. Only one writer can write at a time.
3. Readers and writers cannot access the resource simultaneously.
4. Neither readers nor writers should have priority over the other, ensuring fair access and preventing starvation.