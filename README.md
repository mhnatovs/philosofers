# 🍝 Philosophers

A simulation of the **Dining Philosophers Problem** — a classic concurrency challenge involving threads, mutexes, and the eternal struggle of hungry philosophers.

---

## 📖 About

Five philosophers sit at a round table. Between each pair of philosophers lies a single fork. A philosopher needs **two forks** to eat. They spend their life alternating between **eating**, **sleeping**, and **thinking** — but if they go too long without eating, they **die**.

Your job: make sure no one dies (or detect it instantly if they do).

---

## ⚙️ How It Works

- Each philosopher runs in its own **thread**
- Each fork is protected by a **mutex**
- A dedicated **monitor thread** watches for deaths and checks if everyone has eaten enough
- Timestamps are tracked in **milliseconds** for precision

---

## 🚀 Usage

```bash
make
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

| Argument | Description |
|---|---|
| `number_of_philosophers` | Number of philosophers (and forks) |
| `time_to_die` | Time in ms before a philosopher dies without eating |
| `time_to_eat` | Time in ms it takes to eat |
| `time_to_sleep` | Time in ms spent sleeping |
| `[meals_count]` | Optional: simulation stops when all ate this many times |

### Examples

```bash
# 5 philosophers, dies after 800ms, eats for 200ms, sleeps for 200ms
./philo 5 800 200 200

# Same but stops after each philosopher eats 7 times
./philo 5 800 200 200 7

# Edge case: 1 philosopher (can't eat, dies)
./philo 1 800 200 200
```

---

## 📋 Output Format

```
timestamp_in_ms philosopher_id action
```

```
0       1 has taken a fork
0       1 has taken a fork
0       1 is eating
200     1 is sleeping
400     1 is thinking
800     1 died
```

---

## 🏗️ Project Structure

```
.
├── Makefile
├── philo.h              # structs, prototypes
├── main.c               # entry point, thread creation & joining
├── init.c               # table & philosopher initialization
├── validation.c         # argument validation, ft_atol
├── routine.c            # philosopher & monitor thread routines
├── routine_utils_1.c    # eat, sleep, think actions
└── routine_utils_2.c    # fork handling, death checks
```

---

## 🔒 Synchronization

| Mutex | Protects |
|---|---|
| `forks[i]` | Each individual fork |
| `print_mutex` | Console output (no interleaved logs) |
| `dead_mutex` | `someone_died` flag |
| `meal_mutex` | `last_meal_time` and `meals_eaten` per philosopher |

---

## ✅ Build

```bash
make        # build
make clean  # remove objects
make fclean # remove objects + binary
make re     # rebuild from scratch
```

---

## 🧪 Test Cases

```bash
# Should never die
./philo 5 800 200 200

# Should die
./philo 4 310 200 100

# Stops after 7 meals each
./philo 5 800 200 200 7

# One philosopher — always dies
./philo 1 800 200 200
```

---

## 👤 Author

**mhnatovs** — 42 School
