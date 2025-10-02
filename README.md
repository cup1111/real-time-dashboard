# Real-time Dashboard - Multi-threaded Data Visualization

A high-performance real-time data visualization dashboard built with Qt 6, C++17, and multi-threading architecture.

## Features

- **Multi-threaded Architecture**: 3-10 concurrent sensor threads generating data independently
- **Lock-free Communication**: Custom SPSC ring buffer for efficient thread-safe data transfer
- **Real-time Visualization**: Qt Charts integration with 60 FPS smooth updates
- **Interactive Controls**: 
  - Start/Stop data acquisition
  - Pause/Resume display
  - Adjustable time window (1-60 seconds)
  - Configurable sensor count and sampling rate
  - Mouse wheel zoom
  - Clear data functionality
- **High Performance**: Supports 1k-5k samples/second across multiple sensors
- **Auto-scaling**: Automatic Y-axis range adjustment

## Architecture

```
realtime-dashboard/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── main.cpp
│   ├── app/              # Application initialization
│   │   ├── Application.h
│   │   └── Application.cpp
│   ├── ui/               # User interface components
│   │   ├── MainWindow.h/cpp
│   │   ├── ChartView.h/cpp
│   │   └── ControlPanel.h/cpp
│   ├── core/             # Core data management
│   │   ├── DataModel.h/cpp
│   │   └── Dispatcher.h/cpp
│   └── sensors/          # Sensor simulation
│       └── SensorSimulator.h/cpp
├── include/
│   ├── app/
│   ├── ui/
│   ├── core/
│   │   ├── Sample.h
│   │   └── RingBuffer.h
│   └── sensors/
│       ├── ISensor.h
│       └── SensorConfig.h
└── tests/
    ├── CMakeLists.txt
    └── test_ringbuffer.cpp
```

## Components

### Core Components

- **LockFreeRingBuffer<T>**: Lock-free SPSC ring buffer for thread-safe data transfer
- **DataModel**: Thread-safe time-series data management with sliding window
- **Dispatcher**: Bridges sensor threads and UI thread using Qt signals
- **Sample**: Data structure representing a single sensor reading

### Sensor Layer

- **ISensor**: Abstract sensor interface
- **SensorSimulator**: Synthetic data generator with configurable parameters
  - Sinusoidal patterns with per-sensor frequency variation
  - Gaussian noise injection
  - Configurable sampling rate

### UI Layer

- **MainWindow**: Main application window and lifecycle management
- **ChartView**: Real-time chart widget with zoom and pan capabilities
- **ControlPanel**: Control interface for system configuration

## Requirements

- **Qt 6.x** (Core, Widgets, Charts)
- **C++17** compatible compiler
- **CMake 3.16+**
- **GTest** (optional, for unit tests)

## Building

### Windows with Qt 6

```powershell
# Set Qt path (adjust to your installation)
$env:CMAKE_PREFIX_PATH = "C:\Qt\6.x\msvc2019_64"

# Create build directory
mkdir build
cd build

# Configure
cmake ..

# Build
cmake --build . --config Release

# Run
.\Release\realtime-dashboard.exe
```

### Linux/macOS

```bash
# Install Qt 6
# Ubuntu: sudo apt install qt6-base-dev qt6-charts-dev
# macOS: brew install qt@6

# Build
mkdir build && cd build
cmake ..
make -j$(nproc)

# Run
./realtime-dashboard
```

## Running Tests

```bash
cd build
ctest --output-on-failure
```

Or run the test executable directly:

```bash
./tests/ring_buffer_test
```

## Usage

1. **Configure Sensors**: Set the number of sensors (1-10) and sampling rate (10-5000 Hz)
2. **Start Acquisition**: Click "Start" to begin data generation
3. **Adjust View**: Use the time window slider to change the display duration
4. **Zoom**: Use mouse wheel to zoom in/out
5. **Pause**: Check "Pause Display" to freeze the view (data still accumulates)
6. **Stop**: Click "Stop" to halt all sensors

## Performance Targets

- **Sensors**: 3-5 concurrent sensors
- **Sample Rate**: 1k-5k samples/second total
- **UI Refresh**: 60 FPS smooth rendering
- **Latency**: < 16ms from data generation to display

## Design Patterns

- **SPSC Lock-free Queue**: For producer-consumer communication
- **Signal-Slot Pattern**: Qt's event system for UI updates
- **Dependency Injection**: Through Application class
- **RAII**: Thread lifecycle management with `std::jthread`

## Thread Safety

- Sensors run in independent `std::jthread` instances
- Lock-free ring buffers eliminate contention
- Dispatcher runs on UI thread, receives Qt signals
- DataModel uses `std::mutex` for multi-reader scenarios

## Extending

### Adding New Sensor Types

1. Implement `ISensor` interface
2. Use appropriate ring buffer size
3. Register with Dispatcher

### Custom Data Sources

Replace `SensorSimulator` with real hardware interfaces or network streams.

### Additional Chart Types

Extend `ChartView` to support scatter plots, histograms, or heatmaps.

## License

MIT License - see LICENSE file for details

## Author

Generated for realtime-dashboard project

