cmake_minimum_required(VERSION 3.20)
project(photoclone VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network Concurrent)

add_executable(photoclone
    src/main.cpp
    src/core/Document.cpp
    src/core/Layer.cpp
    src/ai/LocalProvider.cpp
    src/ai/RemoteProvider.cpp
    src/ai/ModelRegistry.cpp
    src/ui/MainWindow.cpp
    src/ui/CanvasWidget.cpp
    src/ui/LayerPanel.cpp
    src/ui/AIPanel.cpp
)

target_include_directories(photoclone PRIVATE src)
target_link_libraries(photoclone PRIVATE
    Qt6::Widgets Qt6::Network Qt6::Concurrent)
