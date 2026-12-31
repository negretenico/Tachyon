# Tachyon

A Binance trade replay engine that reads historical tick data, runs anomaly detection, and produces buy/sell decisions. The deliverable is a per-stage latency table measured in nanoseconds.

Built with C++23 modules, `import std;`, and compiled with MSVC on Windows.

## Architecture

### Pipeline

```
MarketTrade -(MarketTradeToTrade)-> Trade -(TradeToDeviationSignal)-> Signal -(SignalToDecision)-> Decision
```

The pipeline is a sequential `std::views::transform` chain. Each trade flows through every stage before the next trade enters. There is no batching and no threading on the hot path -- this measures per-trade latency, not throughput.

**Anomaly detection** uses an exponentially weighted moving variance (Finch algorithm, alpha=0.5) with a 3-sigma z-score threshold. Two detectors run per trade: one on quantity, one on price. Both apply `std::log` normalization before scoring.

### Execution modes

Tachyon supports two pipeline modes, selected via CLI (`--mode static|live|all`):

- **Static** — reads historical tick data from `order.tick` via `MapViewOfFile`, runs the transform chain synchronously, and exits.
- **Live** — connects to Binance via WebSocket, streams real-time trades through a producer/consumer pair linked by an SPSC ring buffer, and runs the transform chain on the consumer thread.

### Process control flow

```
main
 |
 ├─ parse CLI args
 ├─ install Ctrl+C shutdown handler (SetConsoleCtrlHandler)
 ├─ spawn application jthread ──┐
 |                              |
 |                     PipelineContext { stop_token }
 |                              |
 |                       Run(mode, ctx)
 |                              |
 |                   ┌──────────┴──────────┐
 |                Static               Live
 |              (synchronous)             |
 |                              ┌─────────┴─────────┐
 |                          producer             consumer
 |                        (jthread)             (jthread)
 |                     websocket recv ──SPSC──> transform chain
 |                              |                   |
 |                              └─────────┬─────────┘
 |                                   join() blocks
 |                                   LiveMarketPipeline()
 |                                   blocks until stop
 |
 └─ waitForShutdown() ← blocks on atomic_flag::wait()
```

The key design: `main` creates a `jthread` whose stop token is wrapped in a `PipelineContext` and passed down to all pipelines. The live pipeline's producer and consumer threads loop on this context stop token, **not** their own jthread stop tokens. This means:

1. `LiveMarketPipeline()` blocks on `join()` — the producer/consumer threads keep running because nothing has requested stop on the context token.
2. `main` blocks on `waitForShutdown()` — the application jthread stays alive because `Run()` hasn't returned.
3. On Ctrl+C: the shutdown handler sets the atomic flag and calls `notify_all()`, which unblocks `main`. As `main` returns, the application jthread's destructor calls `request_stop()` on its stop token — the same token the pipeline threads are checking — causing them to exit, join, and tear down cleanly.

The `PipelineContext` is intentionally decoupled from the shutdown handler. Pipelines don't know *why* they're being stopped — they just observe a stop token. This means any future pipeline (e.g., long-polling an HTTP API) follows the same pattern: take a `const PipelineContext&`, loop on `ctx.stopToken`, and block until stop is requested.

## Latency table

All numbers from a single run on the reference hardware. See [Methodology](#methodology) for how to read them.

### End-to-end pipeline

| Benchmark | p50 | p99 | p99.9 | mean | CV |
|-----------|-----|-----|-------|------|----|
| **Full pipeline** (per iteration) | **2.68 ns** | **2.70 ns** | **2.70 ns** | **2.73 ns** | 5% |

This number is the cost of constructing the lazy `std::views` pipeline object per iteration, **not** the cost of materializing it. Google Benchmark calls `DoNotOptimize(signals)` on the view itself. The view is never consumed -- no trade actually flows through the transform chain in this measurement. It captures pipeline setup overhead only.

### Per-stage breakdown

| Stage | N | p50 | p99 | p99.9 | mean | CV | dominant cost |
|-------|---|-----|-----|-------|------|----|---------------|
| MarketTradeToTrade | 100 | 20.18 ns/trade | 20.43 ns | 20.43 ns | 20.43 ns | 8% | `SymbolRegistry::getSymbol` -- hash + linear-probe lookup in a 16K-slot open-addressed table. One L1 hit on warm runs. |
| TradeToDeviationSignal | 1000 | 27.13 ns/trade | 27.67 ns | 27.67 ns | 27.65 ns | 8% | Two Finch EWMA updates + two `std::log` calls + two z-score comparisons. The `log` dominates -- it's ~15-20 cycles on Zen 2. The branch on z-score > 3.0 is almost always not-taken (most trades are normal). |
| SignalToDecision | 100 | 2.43 ns/signal | 2.44 ns | 2.44 ns | 2.42 ns | 4% | A single branch on `DetectorKind`. Fits in one cycle plus branch predictor overhead. The enum is 1 byte; the whole Decision is 17 bytes. |
| StatsPerSymbol lookup | 1 | 2.62 ns | 2.66 ns | 2.66 ns | 2.64 ns | 5% | Array index by `SymbolID` into a fixed 16K-element `std::array`. Pure L1 cache hit at this working set size. |
| StatsPerSymbol lookup | 10 | 32.86 ns | 35.64 ns | 35.64 ns | 33.90 ns | 9% | Same array, 10 lookups. ~3.3 ns/lookup. The slight increase from 2.6 ns reflects loop overhead and possible L1 pressure from 10 distinct symbol slots. |

### Anomaly detector (isolated)

| Detector | N | p50 | p99 | p99.9 | mean | CV |
|----------|---|-----|-----|-------|------|----|
| Quantity spike | 10000 | 8.21 ns/trade | 8.85 ns | 8.85 ns | 8.16 ns | 10% |
| Price spike | 10000 | 7.64 ns/trade | 8.28 ns | 8.28 ns | 8.49 ns | 22% |

Each detector: member-pointer field access, `std::log`, Finch `getZScore` (division + sqrt), threshold compare. The price detector has higher CV because the price distribution in the fixture data has fatter tails, causing more branch mispredictions on the threshold check.

### Finch algorithm (isolated)

| Operation | N | p50 | p99 | p99.9 | mean | CV |
|-----------|---|-----|-----|-------|------|----|
| add (EWMA update) | 1 | 4.33 ns | 4.40 ns | 4.40 ns | 4.35 ns | 3% |
| add | 1000 | 4.48 ns/sample | 4.51 ns | 4.51 ns | 4.48 ns | 1% |
| add | 10000 | 4.51 ns/sample | 5.79 ns | 5.79 ns | 5.14 ns | 19% |
| getZScore | 1 | 175.86 ns | 179.28 ns | 179.28 ns | 176.14 ns | 10% |
| getZScore | 1000 | 3.70 ns/sample | 3.72 ns | 3.72 ns | 3.71 ns | 1% |
| getZScore | 10000 | 3.52 ns/sample | 3.55 ns | 3.55 ns | 3.54 ns | 1% |

`add` is two multiplies and two adds (EWMA mean + variance). At N=10000 the working set exceeds L1 and you see cache misses in the CV spike. `getZScore` at N=1 pays full pipeline fill cost for the division + sqrt; at N=1000+ the CPU's divider is pipelined and amortized.

### Symbol registry

| N | p50 | p99 | p99.9 | mean | CV |
|---|-----|-----|-------|------|----|
| 1 | 13.28 ns | 13.28 ns | 13.28 ns | 13.27 ns | 3% |
| 10 | 12.75 ns/lookup | 13.21 ns | 13.21 ns | 12.91 ns | 5% |

Hash (`std::hash<string_view>`) + mask + linear probe. The table is 16K slots, power-of-2 sized, so the mask is a single AND. With 1-10 symbols the probe almost never chains.

### SPSC ring buffer

| Operation | N | p50 | p99 | p99.9 | mean | CV |
|-----------|---|-----|-----|-------|------|----|
| Push (single-threaded) | 1 | 156.78 ns | 171.24 ns | 171.24 ns | 162.84 ns | 6% |
| Pop (single-threaded) | 1 | 162.17 ns | 162.44 ns | 162.44 ns | 167.81 ns | 9% |
| Push | 1000 | 2.43 ns/op | 2.45 ns | 2.45 ns | 2.57 ns | 14% |
| Pop | 1000 | 2.38 ns/op | 2.38 ns | 2.38 ns | 2.37 ns | 0.5% |
| Concurrent (2 threads) | 1 | 3.73 us | 3.74 us | 3.74 us | 3.67 us | 4% |
| Concurrent (2 threads) | 1000 | 3.97 us/op | 3.98 us | 3.98 us | 4.00 ms | 17% |

At N=1 the per-op cost is dominated by cache-line fill for the first access to the buffer. At N=1000 the amortized cost drops to ~2.4 ns/op, which is essentially the cost of an atomic store with `memory_order_release` on x86 (a plain `MOV` -- no fence needed). The concurrent benchmark pays cross-core cache-line transfer cost (~3.7 us for a single element), which is why the SPSC buffer is not in the hot path of the sequential pipeline.

Cache-line alignment (`alignas(std::hardware_destructive_interference_size)`) on `head`, `cachedHead`, `tail`, `cachedTail` prevents false sharing. The cached indices reduce cross-core coherence traffic by checking a thread-local copy before loading the shared atomic.

### File I/O (not per-trade)

| Method | p50 | p99 | mean |
|--------|-----|-----|------|
| `MapViewOfFile` | 16.1 ms | 16.6 ms | 16.0 ms |
| `ReadFile` (Windows API) | 33.1 ms | 37.1 ms | 32.8 ms |
| `fstream` | 36.9 ms | 37.5 ms | 36.9 ms |

Memory-mapped I/O is 2x faster because it avoids the kernel-to-userspace copy. These are whole-file reads of the tick data, not per-trade costs.

## Methodology

### Timer and framework

All benchmarks use [Google Benchmark v1.9.1](https://github.com/google/benchmark) in release mode (`x64-release`). Wall-clock time (`UseRealTime()`) is the primary metric. CPU time is also recorded but wall-clock is what we report because it captures OS scheduler interference, which is real latency that a trade would experience.

### Warm-up and repetitions

Every benchmark runs with:
- **Minimum warm-up time:** 0.250 seconds (`MinWarmUpTime(0.25)`)
- **Repetitions:** 5 independent runs (`Repetitions(5)`)
- **Aggregation:** Only aggregates are reported (`ReportAggregatesOnly(true)`)

Google Benchmark auto-scales the iteration count within each repetition until the measurement is stable. The 5 repetitions are then aggregated into mean, median, min, max, stddev, p50, p99, and p99.9.

### Percentile calculation

Percentiles are computed over the 5 repetition means using sorted-index interpolation:

```cpp
size_t index = static_cast<size_t>(percentile * (v.size() - 1));
return v[index];
```

With only 5 repetitions, p99 and p99.9 collapse to the same value (index 3 of 5). These are best read as "the high end of the distribution across runs" rather than true tail latency at the 99th percentile of individual operations. To get real p99 per-operation you would need per-iteration timestamps, which Google Benchmark does not provide without custom instrumentation.

### Core pinning

The benchmark process is pinned to core 2 at startup:

```cpp
SetProcessAffinityMask(GetCurrentProcess(), 1 << 2);
```

This is **process-wide** affinity, not per-thread. All benchmark threads (including the concurrent SPSC test) run on core 2. On a Ryzen 5 3600X (6C/12T, 2 CCXs of 3 cores each), core 2 is on the first CCX, sharing 16 MB of L3 with cores 0-2.

### Fixture data

Stage benchmarks use pre-generated fixture data:
- **1,000,000 samples** per fixture
- **Deterministic seed** (44) for reproducibility
- **`std::span` slicing** to select the N-element subset per benchmark parameter, avoiding allocation in the timed section

The full pipeline benchmark reads from `order.tick` via `MapViewOfFile` before the timed loop.

### Compiler and flags

- **MSVC** (latest via Visual Studio)
- **C++23** with `import std;` and C++20 modules (`.ixx`)
- **Release mode** (`x64-release` CMake preset)
- **Dependencies:** Google Benchmark v1.9.1, Catch2 v3.7.1 (fetched via `FetchContent`)

### Sample counts and what "per-trade" means

Benchmarks with an `N` parameter (e.g., `BM_TradeToDeviationSignal/1000`) process N trades in a tight inner loop per iteration. The "per-trade" numbers in this table are `reported_time / N`. Google Benchmark's `SetItemsProcessed` confirms the same rate via `items/s`.

### Run-to-run variance

The CV (coefficient of variation = stddev/mean) column indicates stability:
- **CV < 5%:** Stable. The number is reliable across runs.
- **CV 5-10%:** Normal for sub-10ns measurements. OS jitter and cache state dominate.
- **CV > 10%:** Noisy. Treat the number as order-of-magnitude. Causes include: timer granularity at very small N, cache set conflicts, or Windows scheduler preemption.

## Windows caveats

### What Windows limits

1. **No `isolcpus` / `taskset` equivalent.** `SetProcessAffinityMask` pins to a core, but Windows can still schedule other processes on that core. There is no way to fully isolate a core from OS interrupts and background services without kernel-mode drivers. Numbers below ~5 ns are within the noise floor of a single timer interrupt.

2. **Timer resolution.** `QueryPerformanceCounter` (what Google Benchmark uses on Windows) has ~100 ns resolution on most hardware. Sub-100ns measurements rely on Google Benchmark running millions of iterations and dividing. Individual sub-100ns operations are not directly measurable -- only their amortized average is.

3. **No userspace hardware counters.** Linux `perf_event_open` gives per-benchmark cache miss rates and branch misprediction counts. Windows requires ETW or Intel VTune, neither of which integrates with Google Benchmark's per-iteration model. The "dominant cost" explanations in the table are informed by ISA knowledge (Zen 2 instruction latencies), not measured counters.

4. **Scheduler preemption.** Windows 10's default scheduler quantum is 15.6 ms. A benchmark iteration that takes < 1 ms will almost never be preempted. But the concurrent SPSC benchmark (which runs for milliseconds) can be, which explains its higher CV.

5. **No `CLOCK_MONOTONIC_RAW`.** Windows QPC is monotonic but can be affected by TSC frequency adjustments under thermal throttling. The Ryzen 5 3600X has an invariant TSC, so this is not a concern on this specific hardware, but it may matter on other machines.

### Which digits to trust

| Measurement range | Trustworthy precision | Why |
|-------------------|-----------------------|-----|
| > 1 us | 3 significant figures | Well above timer resolution and scheduler quantum |
| 10-100 ns | 2 significant figures | Amortized over millions of iterations, but OS jitter adds ~1-2 ns |
| < 10 ns | 1 significant figure | At the edge of what amortized timing can resolve. The difference between 2.6 ns and 3.0 ns is real; between 2.64 ns and 2.68 ns is noise |

## Reproducing

```bash
# Configure and build (requires Visual Studio with C++23 module support)
cmake --preset x64-release
cmake --build --preset x64-release

# Run benchmarks (output to target/results.json and console)
./out/build/x64-release/TachyonBenchMark.exe

# Run tests
./out/build/x64-release/TachyonTests.exe
```

The tick data file `order.tick` is copied to the build directory by CMake's post-build step. If `BM_FullPipeline` reports "Could not read trades", the file is missing.

## Reference hardware

| Component | Value |
|-----------|-------|
| CPU | AMD Ryzen 5 3600X (Zen 2), 6C/12T, 3.8 GHz base / 4.4 GHz boost |
| L1d | 32 KB per core, 8-way |
| L2 | 512 KB per core |
| L3 | 16 MB per CCX (2 CCXs, 32 MB total) |
| RAM | DDR4 (speed dependent on BIOS config) |
| OS | Windows 10 Home 10.0.19045 |
| Cache line | 64 bytes (`std::hardware_destructive_interference_size`) |
