# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(servo_driver_pico_c_sdk C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable with all source files
add_executable(servo_driver_pico_c_sdk 
    main.c
    src/servo.c
)

pico_set_program_name(servo_driver_pico_c_sdk "servo_driver_pico_c_sdk")
pico_set_program_version(servo_driver_pico_c_sdk "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(servo_driver_pico_c_sdk 0)
pico_enable_stdio_usb(servo_driver_pico_c_sdk 1)

# Add the standard library to the build
target_link_libraries(servo_driver_pico_c_sdk
    pico_stdlib
    hardware_pwm
    hardware_clocks
    hardware_gpio
)

# Add include directories for headers
target_include_directories(servo_driver_pico_c_sdk PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/include
)

pico_add_extra_outputs(servo_driver_pico_c_sdk)