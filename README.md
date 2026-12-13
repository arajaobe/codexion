*This project has been created as part of the 42 curriculum by arajaobe.*

## Description

**Codexion** is a concurrency simulation written in C using POSIX threads (`pthread`), mutexes, and a custom priority queue.

The program simulates several coders working around a shared table. Each coder needs two USB dongles to compile their code. Because the number of dongles is limited, coders must compete for resources while respecting synchronization rules and time constraints.

Each coder follows a repeating cycle:

1. **Compiling** – A coder acquires two dongles and compiles their code.
2. **Debugging** – After compilation, both dongles are released and the coder starts debugging.
3. **Refactoring** – After debugging, the coder refactors their code.
4. **Requesting dongles** – After refactoring, the coder attempts to acquire two dongles and compile again.

The simulation ends when a coder burns out or when every coder has completed the required number of compilations.

The main objective is to understand and implement thread synchronization, resource management, scheduling algorithms, concurrency, and precise time management.

---

## Features

- One thread per coder.
- Shared dongles protected by mutexes.
- Custom priority queue implementation.
- Two scheduling policies:
  - **FIFO (First In, First Out)** – Requests are processed in arrival order.
  - **EDF (Earliest Deadline First)** – Requests are prioritized according to the earliest burnout deadline.
- Dongle cooldown management.
- Burnout monitoring.
- Thread-safe logging.
- Deadlock prevention.
- Starvation prevention.
- Precise time management in milliseconds.
- Graceful termination of the simulation.
- Memory management and resource cleanup.

---

## Technologies

- C
- POSIX Threads (`pthread`)
- Mutexes (`pthread_mutex_t`)
- Priority queue / binary heap
- `gettimeofday()`
- Makefile
- Linux / Unix environment

---

## Project Structure

```text
codexion/
├── Makefile
├── README.md
├── include/
│   └── main.h       all types and function prototypes
└── src/
    ├── main.c       entry point: read arguments, set up, run, clean up
    ├── parse.c      argument parsing and validation
    ├── setup.c      allocation and initialisation, then cleanup
    ├── run.c        start the clock, create and join all threads
    ├── clock.c      time helpers and the shared "running" flag
    ├── print.c      thread-safe log output
    ├── line.c       the priority queue (binary min-heap) of a dongle
    ├── usb.c        waiting for and taking two dongles
    ├── coder.c      the life of one coder thread
    └── watcher.c    the monitor thread
```

Main types (in `main.h`):

| Type | Represents |
|---|---|
| `t_rules` | The 8 program arguments, with the subject's names |
| `t_hub` | The whole simulation (shared by every thread) |
| `t_dev` | One coder |
| `t_usb` | One USB dongle |
| `t_line` | The waiting line of one dongle (a heap) |
| `t_ticket` | One coder's request for a dongle |

---

## Instructions

### Requirements

Make sure the following tools are installed:

- GCC or another compatible C compiler
- Make
- POSIX threads
- Git

On Debian or Ubuntu:

```bash
sudo apt update
sudo apt install build-essential git
```

### Compilation

Clone the repository:

```bash
git clone <repository_url>
cd Codexion
```

Compile the project:

```bash
make
```

The executable will be generated as:

```bash
./codexion
```

### Makefile Commands

| Command | Description |
|---|---|
| `make` | Compile the project |
| `make all` | Compile the project |
| `make clean` | Remove object files |
| `make fclean` | Remove object files and executable |
| `make re` | Clean and rebuild the project |

---

## Usage

The program requires exactly eight arguments:

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

### Arguments

| Argument | Description | Unit |
|---|---|---|
| `number_of_coders` | Number of coders and dongles | Integer |
| `time_to_burnout` | Maximum time a coder can wait before burning out | Milliseconds |
| `time_to_compile` | Time required to compile code | Milliseconds |
| `time_to_debug` | Time spent debugging | Milliseconds |
| `time_to_refactor` | Time spent refactoring | Milliseconds |
| `number_of_compiles_required` | Number of compilations required for each coder | Count |
| `dongle_cooldown` | Time a dongle remains unavailable after being released | Milliseconds |
| `scheduler` | Resource scheduling algorithm (`fifo` or `edf`) | String |

All arguments are mandatory.

Invalid inputs must be rejected, including:

- Missing arguments.
- Negative values.
- Invalid integers (signs, spaces, decimals or letters are refused).
- A `number_of_coders` outside the range `1`–`400`.
- An unsupported scheduler.
- Values outside the supported integer range.

`number_of_coders` is capped at 400 as a safety limit, to keep the number of threads the program creates (one per coder plus the monitor) within what a typical system allows.

The other numeric arguments may be `0`: for example a `time_to_compile` of `0` means compiling takes no time, and a `number_of_compiles_required` of `0` ends the simulation immediately.

The scheduler must be exactly:

```text
fifo
```

or:

```text
edf
```

### Example

```bash
./codexion 4 800 200 200 200 5 50 fifo
```

This example runs a simulation with:

- 4 coders.
- 4 dongles.
- 800 ms before burnout.
- 200 ms to compile.
- 200 ms to debug.
- 200 ms to refactor.
- 5 required compilations per coder.
- 50 ms dongle cooldown.
- FIFO scheduling.

### Another Example: EDF Scheduling

```bash
./codexion 5 1000 150 200 200 3 50 edf
```

This starts a simulation with five coders using the EDF scheduling policy.

---

## Simulation Lifecycle

Each coder follows the same lifecycle:

```text
        ┌──────────────────┐
        │ Request dongles  │
        └────────┬─────────┘
                 │
                 ▼
        ┌──────────────────┐
        │ Acquire 2 dongles│
        └────────┬─────────┘
                 │
                 ▼
        ┌──────────────────┐
        │    COMPILING     │
        └────────┬─────────┘
                 │
                 ▼
        ┌──────────────────┐
        │   DEBUGGING      │
        └────────┬─────────┘
                 │
                 ▼
        ┌──────────────────┐
        │   REFACTORING    │
        └────────┬─────────┘
                 │
                 ▼
        ┌──────────────────┐
        │ Request dongles  │
        └────────┬─────────┘
                 │
                 └──────────► Repeat
```

The simulation stops when:

- A coder burns out; or
- All coders reach the required number of compilations.

---

## Scheduling Algorithms

### FIFO — First In, First Out

FIFO gives priority to the coder whose dongle request arrived first.

The scheduler maintains requests in arrival order.

Example:

```text
Coder 3 requests dongles
Coder 1 requests dongles
Coder 4 requests dongles

Priority:
Coder 3 → Coder 1 → Coder 4
```

This policy provides fair access based on request order.

### EDF — Earliest Deadline First

EDF prioritizes the coder with the earliest burnout deadline.

The deadline is calculated as:

```text
deadline = last_compile_start + time_to_burnout
```

The coder with the smallest deadline receives priority.

Example:

```text
Coder 1 deadline = 1500 ms
Coder 2 deadline = 1200 ms
Coder 3 deadline = 1800 ms

Priority:
Coder 2 → Coder 1 → Coder 3
```

EDF helps prioritize coders who are closest to burning out.

When deadlines are equal, the request made first wins, and if that is also equal, the lower coder number wins. This makes the order fully deterministic (see `comes_first` in `src/line.c`).

### How the queue works

Each dongle has its own waiting line (`t_line`), implemented as a binary min-heap in an array: the ticket that must be served first is always at index 0. Adding a ticket (`line_add`) puts it at the end and moves it up; removing the first ticket (`line_remove_first`) moves the last ticket to the top and moves it down. Both are O(log n).

A dongle is only ever shared by its two neighbours, and a coder has at most one ticket per dongle at a time, so each line holds at most 2 tickets.

---

## Blocking Cases Handled

Concurrency introduces several problems that must be handled correctly.

### 1. Deadlock Prevention

A deadlock can occur when multiple coders hold one dongle and wait indefinitely for another.

For example:

```text
Coder 1 holds Dongle 1 and waits for Dongle 2.
Coder 2 holds Dongle 2 and waits for Dongle 1.
```

Both coders wait forever.

This project breaks two of the four Coffman conditions:

- **No "hold and wait":** a coder takes its two dongles **together, in one step** (`try_take_both` in `src/usb.c`), or takes none. It never holds one dongle while waiting for the other.
- **No circular wait on the mutexes:** when a coder locks the mutexes of its two dongles, it always locks the one placed first in the table first (`lock_both`). Every thread uses the same order, so no cycle of threads waiting on each other's mutex can form.

The waiting lines cannot form a cycle either: a ticket has the same priority in both lines it sits in, and priorities are a strict total order (deadline or time, then coder number). The ticket with the highest priority overall is therefore first in both of its lines, and that coder can always go ahead.

### 2. Starvation Prevention

Starvation occurs when a coder continuously waits for resources while other coders repeatedly receive them.

The scheduler must ensure fair arbitration:

- FIFO respects request arrival order.
- EDF respects the earliest burnout deadline.
- Waiting coders must not be ignored indefinitely.

A coder can only take a dongle if its ticket is **first** in that dongle's waiting line. A neighbour that has just compiled must queue behind the coder that was already waiting, so the same coder cannot grab the dongles again and again. To spread the first requests out, coders with an even number start 1 ms later.

### 3. Dongle Cooldown

After a coder releases a dongle, it cannot immediately be used again.

The dongle must remain unavailable until its cooldown expires.

```text
Dongle released
      │
      ▼
Cooldown begins
      │
      ▼
Cooldown expires
      │
      ▼
Dongle becomes available
```

When a coder gives a dongle back (`give_back_usbs` in `src/coder.c`), the dongle's `ready_at` is set to `now + dongle_cooldown`. A dongle can only be taken when `now >= ready_at` (`can_take` in `src/usb.c`).

### 4. Precise Burnout Detection

Each coder has a burnout deadline.

If a coder does not begin compiling within the allowed time since their last compile start, or since the simulation began for their first compilation, they burn out.

The monitor thread (`watcher_life` in `src/watcher.c`) checks every coder about once per millisecond. A coder has burned out when `now >= last_compile_start + time_to_burnout` and they still need more compiles. The burnout is therefore printed about 1 ms after it happens, well within the 10 ms limit.

All waits (`wait_ms` in `src/clock.c`) sleep in 0.5 ms steps and stop as soon as the simulation ends, so every thread finishes quickly after a burnout.

### 5. Race Conditions

Race conditions can occur when several threads access or modify shared data simultaneously.

Shared resources include:

- Dongle availability.
- Dongle cooldown timestamps.
- Coder states.
- Compile counters.
- Simulation stop state.
- Scheduling queue.
- Burnout information.

Every one of these is read and written only while holding the right mutex (see the next section).

### 6. Log Serialization

Several coder threads may print messages at the same time.

Without synchronization, messages could be mixed together.

A dedicated logging mutex ensures that each message is printed atomically and that output remains readable.

While holding the logging mutex, `say` (in `src/print.c`) checks the `running` flag and prints nothing once the simulation has ended. The monitor uses `say_burned_out`, which sets `running` to 0 and prints the burnout line inside that same critical section. So no coder message can appear after `burned out`.

---

## Thread Synchronization Mechanisms

This project uses POSIX threading primitives to coordinate coders, dongles, the scheduler, and the monitor.

### `pthread_mutex_t`

The program uses only mutexes. There are three kinds:

| Mutex | Protects |
|---|---|
| `t_usb.lock` (one per dongle) | `taken`, `ready_at` and the waiting line of that dongle |
| `t_hub.run_lock` | the `running` flag, and each coder's `last_compile_start` and `compiles_done` (written by the coder, read by the monitor) |
| `t_hub.print_lock` | standard output, so two lines never mix |

When two mutexes are held at once, they are always taken in the same order, so they cannot deadlock:

- two dongle locks: the dongle placed first in the table first (`lock_both`);
- `print_lock` before `run_lock` (in `say` and `say_burned_out`).

### Waiting for dongles

A coder that needs two dongles:

1. Puts a ticket in the waiting line of both dongles (`take_usbs` in `src/usb.c`).
2. Locks both dongles and checks that each one is not taken, has finished its cooldown, and has this coder's ticket first.
3. If so, it removes its tickets and takes both dongles in that same locked step. Otherwise it unlocks them, sleeps 0.5 ms and tries again.

Condition variables are allowed by the subject but are not required. They are not used here because a coder waits for **two** dongles at once, and a thread can only sleep on one condition variable at a time. A 0.5 ms retry loop is simpler and reacts well within a millisecond.

### Coder Threads

Each coder is represented by a separate thread created using:

```c
pthread_create()
```

Coder threads execute their own lifecycle:

- Request dongles.
- Compile.
- Debug.
- Refactor.
- Repeat until the simulation stops or the required number of compilations is reached.

### Monitor Thread

A separate monitor thread supervises the simulation.

Its responsibilities include:

- Checking coder burnout deadlines.
- Detecting when a coder burns out.
- Detecting when all coders have completed their required compilations.
- Stopping the simulation.
- Coordinating termination with coder threads.

### Thread-Safe Communication

Shared state is never modified without appropriate synchronization.

Coders and the monitor never talk to each other directly. They only share data in `t_hub`, and always through a mutex:

- A coder writes its `last_compile_start` and `compiles_done` under `run_lock`; the monitor reads them under `run_lock`.
- The monitor stops the simulation by setting `running` to 0 under `run_lock`. Every coder checks it (`is_running`) between steps and while waiting or sleeping, then leaves its loop.
- If a thread cannot be created, `run_hub` stops the simulation and joins the threads already started before freeing anything.

---

## Dongle Management

The number of dongles is equal to the number of coders.

For example:

```text
4 Coders = 4 Dongles
```

The dongles are arranged in a circle: coder `N` uses dongle `N` on the left and dongle `N + 1` on the right, and the last coder's right dongle is dongle 1. With only one coder there is only one dongle: the coder takes it but can never compile, so they burn out after `time_to_burnout`.

Each coder requires two dongles simultaneously to compile.

When compilation finishes:

1. The coder releases both dongles.
2. The cooldown period begins for each dongle.
3. The coder starts debugging.
4. The coder starts refactoring.
5. The coder requests dongles again.

A coder must never compile while holding fewer than two dongles.

---

## Logging Format

Each state change must follow the required format:

```text
timestamp_in_ms X has taken a dongle
timestamp_in_ms X is compiling
timestamp_in_ms X is debugging
timestamp_in_ms X is refactoring
timestamp_in_ms X burned out
```

Where:

- `timestamp_in_ms` is the elapsed time in milliseconds since the simulation started.
- `X` is the coder ID.

### Example Output

```text
0 1 has taken a dongle
1 1 has taken a dongle
1 1 is compiling
201 1 is debugging
401 1 is refactoring
405 2 has taken a dongle
406 2 has taken a dongle
406 2 is compiling
606 2 is debugging
806 2 is refactoring
1204 3 burned out
```

Logs are protected by a mutex to prevent messages from different threads from mixing.

---

## Testing

Testing is important to verify synchronization, scheduling, timing, and memory management.

### Basic Test

```bash
./codexion 4 800 200 200 200 5 50 fifo
```

### FIFO Test

```bash
./codexion 5 1000 100 200 200 3 20 fifo
```

### EDF Test

```bash
./codexion 5 1000 100 200 200 3 20 edf
```

### Single Coder Test

```bash
./codexion 1 800 200 100 100 3 50 fifo
```

### Cooldown Test

```bash
./codexion 4 1000 100 100 100 3 300 fifo
```

### Invalid Arguments

```bash
./codexion
./codexion 4 -100 200 200 200 5 50 fifo
./codexion 4 800 2.5 200 200 5 50 fifo
./codexion 0 800 200 200 200 5 50 fifo
./codexion 4 800 200 200 200 5 50 invalid
```

All invalid arguments should produce a clear error message and terminate safely.

### Memory Leak Testing

Use Valgrind to check memory management:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./codexion 4 800 200 200 200 5 50 fifo
```

### Thread Testing

Test the program with different numbers of coders and different timing parameters to detect:

- Deadlocks.
- Starvation.
- Race conditions.
- Incorrect cooldown handling.
- Incorrect deadlines.
- Thread termination problems.
- Memory leaks.

---

## Resources

### Documentation

- [POSIX Threads (pthreads)](https://youtube.com/playlist?list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2&si=bfsTf6LrAbGRI3Cn)
- [gettimeofday](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)
- [clock_gettime](https://man7.org/linux/man-pages/man2/clock_gettime.2.html)
- [Binary Heap / Priority Queue](https://en.wikipedia.org/wiki/Binary_heap)
- [Deadlock](https://en.wikipedia.org/wiki/Deadlock)
- [Race Condition](https://en.wikipedia.org/wiki/Race_condition)
- [Scheduling Algorithms](https://en.wikipedia.org/wiki/Scheduling_(computing))

### AI Usage

AI tools (Claude) were used during the development of Codexion for:

- **Reviewing the project against the subject**, which found a reversed FIFO comparison, a wrong burnout message, norm errors, and messages that could be printed after a burnout.
- **Refactoring the code** into a simpler structure with clearer names (the current file layout, types and function names), and fixing the issues above.
- **Testing:** argument validation, FIFO/EDF scenarios, burnout timing, Valgrind (memcheck, helgrind, drd).
- **Writing documentation:** parts of this README.

All AI-generated code was reviewed, tested and understood before being kept, and every part of the project must be explainable during peer evaluation.

---

## Learning Objectives

Through Codexion, the project aims to develop the following skills:

- Thread creation and management.
- Synchronization of concurrent processes.
- Mutexes and lock ordering.
- Resource allocation and arbitration.
- Priority queue implementation.
- FIFO and EDF scheduling.
- Deadlock prevention.
- Starvation prevention.
- Time management and deadline monitoring.
- Race condition prevention.
- Thread-safe programming.
- Debugging concurrent applications.
- Memory management in C.
