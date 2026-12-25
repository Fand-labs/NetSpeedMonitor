cmake_minimum_required(VERSION 3.16)
project(NetSpeedMonitor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT WIN32)
    message(FATAL_ERROR "NetSpeedMonitor targets Windows only.")
endif()

add_executable(NetSpeedMonitor WIN32
    src/main.cpp
    src/NetworkInterface.cpp
    src/NetworkMonitor.cpp
    src/OverlayWindow.cpp
    src/SystemTray.cpp
    src/Settings.cpp
    src/resources/app.rc
)

target_include_directories(NetSpeedMonitor PRIVATE src src/resources)
target_compile_definitions(NetSpeedMonitor PRIVATE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    _WIN32_WINNT=0x0A00
    UNICODE
    _UNICODE
)

target_link_libraries(NetSpeedMonitor PRIVATE
    iphlpapi
    ws2_32
    gdi32
    user32
    kernel32
    advapi32
    shell32
    comctl32
)

if(MSVC)
    target_compile_options(NetSpeedMonitor PRIVATE /W3 /EHsc /O2 /MT)
    set_target_properties(NetSpeedMonitor PROPERTIES
        LINK_FLAGS "/SUBSYSTEM:WINDOWS")
else()
    target_compile_options(NetSpeedMonitor PRIVATE -Wall -Wextra -O2)
    set_target_properties(NetSpeedMonitor PROPERTIES
        LINK_FLAGS "-mwindows -static")
endif()

set_target_properties(NetSpeedMonitor PROPERTIES
    OUTPUT_NAME "NetSpeedMonitor"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
