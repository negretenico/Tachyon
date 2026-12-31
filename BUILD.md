# Building and Running Tachyon

## Prerequisites

- Visual Studio 2022 with C++23 module support
- CMake 4.0+
- Ninja build system (included with VS)

## Building

```bash
cmake --preset x64-release
cmake --build out/build/x64-release
```

For debug builds:

```bash
cmake --preset x64-debug
cmake --build out/build/x64-debug
```

## Running

### Direct

```bash
./out/build/x64-release/Tachyon.exe --mode <mode>
```

### CMake targets

```bash
cmake --build out/build/x64-release --target run-app
```

To override the mode (defaults to `all`):

```bash
cmake --build out/build/x64-release --target run-app -DTACHYON_MODE=live
```

### Modes

| Mode | Flag | Description |
|------|------|-------------|
| **static** | `--mode static` | Reads historical tick data from `order.tick` via memory-mapped I/O, runs the transform chain synchronously, and exits. |
| **live** | `--mode live` | Connects to Binance via WebSocket, streams real-time trades through a producer/consumer SPSC ring buffer, and runs the transform chain on the consumer thread. Runs until Ctrl+C. |
| **all** | `--mode all` | Runs static first, then live. Static completes and prints its output, then live takes over and runs until Ctrl+C. |

### Tests

```bash
./out/build/x64-release/TachyonTests.exe
```

Or via CMake:

```bash
cmake --build out/build/x64-release --target run-tests
```

### Benchmarks

```bash
./out/build/x64-release/TachyonBenchMark.exe
```

```bash
./out/build/x64-release/TachyonBenchMark.exe --benchmark_filter=BM_{TestName}
```

Or via CMake:

```bash
cmake --build out/build/x64-release --target run-benchmark
```

## Docker

Requires [Docker Desktop](https://www.docker.com/products/docker-desktop/) with Windows containers enabled.

### Build the image

```bash
docker build -t tachyon .
```

### Run

```bash
docker run tachyon                     # live mode (default)
docker run tachyon --mode static       # static mode
docker run tachyon --mode all          # static then live
```
