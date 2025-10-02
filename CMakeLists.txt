cmake_minimum_required(VERSION 3.16)
project(realtime-dashboard VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Find Qt6 packages
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Charts)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/app/Application.cpp
    src/ui/MainWindow.cpp
    src/ui/ChartView.cpp
    src/ui/ControlPanel.cpp
    src/core/DataModel.cpp
    src/core/Dispatcher.cpp
    src/sensors/SensorSimulator.cpp
)

set(HEADERS
    include/app/Application.h
    include/ui/MainWindow.h
    include/ui/ChartView.h
    include/ui/ControlPanel.h
    include/core/DataModel.h
    include/core/Sample.h
    include/core/RingBuffer.h
    include/core/Dispatcher.h
    include/sensors/ISensor.h
    include/sensors/SensorSimulator.h
    include/sensors/SensorConfig.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link Qt libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Charts
)

# Platform-specific settings
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE ON
    )
endif()

# Optional: Enable testing
option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

