# Build Instructions

## Prerequisites

### Windows

1. Install **Qt 6.x** from [qt.io](https://www.qt.io/download-qt-installer)
   - Select components: Qt Charts, Developer and Designer Tools
   - Recommended: Qt 6.5 or later with MSVC 2019/2022

2. Install **CMake 3.16+**
   - Download from [cmake.org](https://cmake.org/download/)
   - Or use: `winget install Kitware.CMake`

3. Install **Visual Studio 2019/2022** with C++ development tools

4. (Optional) Install **GTest** for unit tests
   - Using vcpkg: `vcpkg install gtest:x64-windows`

### Linux (Ubuntu/Debian)

```bash
# Install Qt 6
sudo apt update
sudo apt install qt6-base-dev qt6-charts-dev libqt6charts6-dev

# Install build tools
sudo apt install build-essential cmake ninja-build

# Install GTest (optional)
sudo apt install libgtest-dev
```

### macOS

```bash
# Install Qt 6
brew install qt@6

# Install CMake
brew install cmake

# Install GTest (optional)
brew install googletest
```

## Building the Project

### Windows (PowerShell)

```powershell
# Navigate to project directory
cd realtime-dashboard

# Set Qt path (adjust to your installation)
$env:CMAKE_PREFIX_PATH = "C:\Qt\6.5.0\msvc2019_64"

# Create and enter build directory
New-Item -ItemType Directory -Force -Path build
Set-Location build

# Configure with CMake
cmake .. -G "Visual Studio 17 2022" -A x64

# Build
cmake --build . --config Release

# Run the application
.\Release\realtime-dashboard.exe
```

### Windows (Visual Studio Developer Command Prompt)

```cmd
cd realtime-dashboard
set CMAKE_PREFIX_PATH=C:\Qt\6.5.0\msvc2019_64

mkdir build
cd build
cmake .. -G "Ninja" -DCMAKE_BUILD_TYPE=Release
cmake --build .

realtime-dashboard.exe
```

### Linux

```bash
cd realtime-dashboard

# Create build directory
mkdir build && cd build

# Configure
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build (parallel)
make -j$(nproc)

# Run
./realtime-dashboard
```

### macOS

```bash
cd realtime-dashboard

# Set Qt path if needed
export CMAKE_PREFIX_PATH="/opt/homebrew/opt/qt@6"

mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(sysctl -n hw.ncpu)

./realtime-dashboard
```

## Build Options

### Disable Tests

```bash
cmake .. -DBUILD_TESTS=OFF
```

### Debug Build

```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
```

### Custom Qt Location

```bash
cmake .. -DCMAKE_PREFIX_PATH="/path/to/Qt/6.x/compiler"
```

## Running Tests

If GTest is available and tests are built:

```bash
cd build
ctest --output-on-failure -C Release

# Or run directly
./tests/ring_buffer_test  # Linux/macOS
.\tests\Release\ring_buffer_test.exe  # Windows
```

## Troubleshooting

### Qt Not Found

**Error**: `Could not find a package configuration file provided by "Qt6"`

**Solution**: Set `CMAKE_PREFIX_PATH` to your Qt installation:
- Windows: `C:\Qt\6.x\msvc2019_64`
- Linux: `/usr/lib/x86_64-linux-gnu/cmake/Qt6`
- macOS: `/opt/homebrew/opt/qt@6`

### Qt Charts Not Found

**Error**: `Could not find a package configuration file provided by "Qt6Charts"`

**Solution**: Ensure Qt Charts module is installed. Reinstall Qt with Charts component.

### C++17 Compiler Error

**Error**: Compiler doesn't support C++17

**Solution**: 
- Windows: Use Visual Studio 2017 or later
- Linux: Use GCC 7+ or Clang 5+
- macOS: Use Xcode 10+ or Homebrew GCC

### GTest Not Found (Non-fatal)

**Warning**: `GTest not found, tests will not be built`

**Solution**: This is optional. Install GTest or proceed without tests:
```bash
# Ubuntu
sudo apt install libgtest-dev

# macOS
brew install googletest

# Windows (vcpkg)
vcpkg install gtest
cmake .. -DCMAKE_TOOLCHAIN_FILE=[vcpkg root]/scripts/buildsystems/vcpkg.cmake
```

## IDE Integration

### Visual Studio Code

1. Install extensions:
   - C/C++
   - CMake Tools
   - Qt Configure

2. Open folder in VS Code
3. Select kit (e.g., "Visual Studio Community 2022")
4. Configure and build using CMake Tools

### Qt Creator

1. Open `CMakeLists.txt` as project
2. Configure kit with Qt 6
3. Build and Run (Ctrl+R)

### CLion

1. Open project folder
2. CLion will automatically detect CMakeLists.txt
3. Set CMake options in Settings > Build > CMake
4. Build and Run

## Performance Tips

- Use Release build for best performance
- Enable compiler optimizations:
  ```bash
  cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-O3 -march=native"
  ```
- On Windows, prefer MSVC over MinGW for Qt applications

