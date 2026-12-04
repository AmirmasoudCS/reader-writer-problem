# Reader-Writer Problem

Implementation of the **Readers-Writers Problem** using semaphores and POSIX threads in C.

## Problem Description

The Readers-Writers Problem is a synchronization problem in Operating Systems involving multiple processes accessing a shared resource.

Readers can access the resource simultaneously, while writers require exclusive access. The synchronization must ensure that readers and writers never access the resource simultaneously, while allowing multiple readers to read at the same time.

Neither readers nor writers should have priority over the other.

## Implementation

The program uses three semaphores:

| Semaphore | Purpose |
|---|---|
| `service_queue` | Coordinates the entry of readers and writers. |
| `reader_count_me` | Protects the shared reader counter. |
| `resource` | Controls access to the shared resource. |

The program creates 8 reader threads and 3 writer threads. Their creation order is randomized using the Fisher-Yates shuffle algorithm.

Terminal output is color-coded: readers are displayed in blue and writers in yellow.

## Compilation and Execution

Compile using GCC:

```bash
gcc main.c -o main.exe
```

Run the program:

```powershell
.\main.exe
```