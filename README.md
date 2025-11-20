# LimitOrderBookSimulator

A compact C++ simulator and backtesting toolkit I built for limit order book (LOB) experiments, with optional deep-learning inference via LibTorch.

## Why I built this

I wanted a small, fast C++ playground for microstructure work:

- Load high-frequency order book CSVs (LOBSTER-style).
- Maintain fixed-length history windows for ML models (e.g. DeepLOB-style inputs).
- Run simple execution/backtest loops with minimal overhead.
- Call TorchScript models from C++ to test inference latency and end-to-end behaviour.

The code is structured so I can swap models, execution rules, or data sources without dragging in a huge framework. If someone else wants to re-use it, they can, but the primary goal is to support my own LOB research and experiments.

## What it does (core components)

- Streams paired order book and message CSVs (LOBSTER-style) with `lob::L2Streamer`.
- Stores snapshots in a compact `Snap` structure (e.g. 10-level LOB → 40 floats).
- Maintains a contiguous history window via `Ring40<H>` to feed ML models.
- Loads TorchScript models with `TorchModel` and runs inference on `[H x 40]` float windows.
- Provides a tiny trading component (`Trader`) to execute simple market orders and compute PnL for quick backtests.
- Includes example executables (`demo`, `backtest`) that show how I load data, run inference, measure latency, and report results.

## Design choices / standout points

- Focused on **throughput**: inner loops avoid heavy allocations and unnecessary abstractions.
- LibTorch integration is kept minimal: it’s meant for **inference-only** workflows (models are trained in Python and exported as TorchScript).
- Components are deliberately small and separated:
  - streaming and parsing,
  - history buffer,
  - model wrapper,
  - trading logic.

That makes it easy for me to plug in a different model, change execution rules, or point to a new dataset without rewriting everything.

## How I run it

### Requirements

- CMake ≥ 3.16  
- C++17-compatible compiler (clang++ / gcc)  
- LibTorch (PyTorch C++ distribution) if I want ML-enabled builds and the `backtest` executable

### Build (out-of-source)

```bash
mkdir -p build
cd build
# point to your libtorch folder if not in the default location
cmake -DCMAKE_PREFIX_PATH="$HOME/Downloads/libtorch" ..
cmake --build . --config Release
