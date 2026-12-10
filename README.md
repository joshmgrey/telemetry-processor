# Telemetry Processor

![CI](https://github.com/joshmgrey/telemetry-processor/actions/workflows/ci.yml/badge.svg)

A multithreaded satellite telemetry pipeline in C++17. Simulated satellites run on their own producer threads and stream readings into a thread-safe queue, where a pool of worker threads processes them and flags anomalies such as low battery, high temperature, and weak signal.

The project focuses on core concurrency patterns: producer-consumer queues, condition variables, RAII thread management, clean shutdown, and lock-free shared state where possible. Every push is built and tested on GCC and MSVC and checked for data races under ThreadSanitizer.

## Architecture

```
 Satellite threads (producers)        Worker pool (consumers)
 ┌──────────────┐
 │ ISS (Zarya)  │──┐                  ┌──────────┐
 └──────────────┘  │   ┌───────────┐  │ Worker 0 │──┐
 ┌──────────────┐  ├──▶│ Thread-   │─▶└──────────┘  │   ┌─────────────────┐
 │ NOAA-20      │──┤   │ safe      │                ├──▶│ AnomalyDetector │
 └──────────────┘  │   │ queue     │  ┌──────────┐  │   │ (shared, const) │
 ┌──────────────┐  │   └───────────┘─▶│ Worker 1 │──┘   └─────────────────┘
 │ Landsat 9    │──┘                  └──────────┘
 └──────────────┘
```

| Component | Responsibility |
|---|---|
| `ThreadSafeQueue<T>` | Header-only queue guarded by a `std::mutex` and `std::condition_variable`. `pop()` blocks until an item arrives or the queue is closed. |
| `Satellite` | Owns a producer thread that generates `TelemetryReading`s and pushes them into the shared queue. |
| `TelemetryReading` | Plain data struct: satellite ID and name, timestamp, battery, temperature, signal strength. |
| `AnomalyDetector` | Stateless rules engine with configurable `Thresholds`. Returns every anomaly a reading triggers. |

## Design decisions

- **Condition variable, not polling.** Workers sleep in `pop()` until an item is pushed, so idle workers use no CPU. The wait uses a predicate to handle spurious wakeups.
- **Clean shutdown.** `close()` wakes every waiting worker. Workers drain the remaining items, then `pop()` returns `std::nullopt` and they exit. Items pushed after `close()` are rejected.
- **Shutdown order.** All producers are joined before the queue is closed, so no reading is pushed into a closed queue and dropped.
- **RAII for threads.** `Satellite`'s destructor joins its thread, so a joinable `std::thread` is never destroyed, which would call `std::terminate`. Copying is deleted because a thread can't be shared by two owners.
- **No locks where none are needed.** `AnomalyDetector::detect` is `const` and the detector holds no mutable state, so all workers share one instance without synchronization. The anomaly count uses `std::atomic<int>` instead of a mutex.
- **Short critical sections.** Workers release the print lock before doing simulated work, so one worker's processing never blocks another's output.
- **One random generator per thread.** Each producer owns its own `std::mt19937`, so no generator state is shared between threads.

## Build and run

Requires CMake 3.20+ and a C++17 compiler (tested with MSVC 2019, GCC, and Clang).

```bash
cmake -S . -B build
cmake --build build --config Debug
./build/telemetry            # Linux/macOS
.\build\Debug\telemetry.exe  # Windows
```

## Tests

Tests use [GoogleTest](https://github.com/google/googletest), downloaded automatically by CMake on the first build.

```bash
ctest --test-dir build -C Debug --output-on-failure
```

The suite covers:

- **Queue behavior:** FIFO order, `nullopt` after close, and pushes after close being ignored.
- **Concurrency stress test:** 4 producers push 4,000 items while 3 consumers pop them. The test checks both the count and the sum, so any lost or duplicated item fails it.
- **Anomaly rules:** normal readings, single and multiple anomalies, values exactly at a threshold, and custom thresholds.

## Continuous integration

GitHub Actions runs on every push and pull request:

- Build and test on **Ubuntu (GCC)** and **Windows (MSVC)**
- A separate build with **Clang ThreadSanitizer** that fails the run on any detected data race

## Project structure

```
telemetry-processor/
├── include/
│   ├── AnomalyDetector.h
│   ├── Satellite.h
│   ├── TelemetryReading.h
│   └── ThreadSafeQueue.h
├── src/
│   ├── AnomalyDetector.cpp
│   ├── Satellite.cpp
│   └── main.cpp
├── tests/
│   ├── AnomalyDetectorTests.cpp
│   └── ThreadSafeQueueTests.cpp
├── .github/workflows/ci.yml
└── CMakeLists.txt
```

## Roadmap

- [x] Thread-safe queue with clean shutdown
- [x] Satellite producer threads
- [x] Anomaly detection with configurable thresholds
- [x] GoogleTest suite with a concurrency stress test
- [x] CI on GCC and MSVC with ThreadSanitizer
- [ ] Throughput benchmark across worker counts
- [ ] clang-format check in CI

## Author

**Josh Grey**
[GitHub](https://github.com/joshmgrey) · [LinkedIn](https://linkedin.com/in/joshmgrey6)
