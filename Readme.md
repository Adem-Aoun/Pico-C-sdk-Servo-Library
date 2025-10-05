# Raspberry Pi Pico Servo Driver

A comprehensive servo motor control library for the Raspberry Pi Pico using the C SDK. This library provides both simple direct control and smooth motion control for up to 8 servo motors simultaneously.

## Features

* ✅ Control up to 8 servo motors simultaneously
* ✅ Hardware PWM for precise servo control
* ✅ Direct angle control (0-180°)
* ✅ Smooth motion with configurable speed (degrees/second)
* ✅ Microsecond-level pulse width control
* ✅ Individual servo calibration
* ✅ Non-blocking movement updates
* ✅ Built-in status monitoring and debugging
* ✅ Demo functions included

## Hardware Requirements

* Raspberry Pi Pico / Pico W
* Standard hobby servo motors (50Hz PWM)
* External power supply for servos (5V recommended)
* Common ground between Pico and servo power supply

## Pin Connections

```
Servo Signal Pin → Any PWM-capable GPIO (0-28)
Servo VCC        → 5V External Power Supply
Servo GND        → Common Ground (Pico GND + Power Supply GND)
```

⚠️  **Important** : Do NOT power servos directly from the Pico's 3.3V or 5V pins. Use an external power supply!

## Project Structure

```
servo_driver_pico_c_sdk/
├── build/                  # Build output (generated)
├── include/
│   └── servo.h            # Header file with API declarations
├── src/
│   └── servo.c            # Implementation file
├── main.c                 # Example usage and demos
├── CMakeLists.txt         # Build configuration
├── pico_sdk_import.cmake  # Pico SDK import script
├── .gitignore             # Git ignore rules
└── README.md              # This file
```

## Building the Project

### Prerequisites

1. Install the Pico SDK:

```bash
cd ~
git clone https://github.com/raspberrypi/pico-sdk.git
cd pico-sdk
git submodule update --init
```

2. Install build tools:

```bash
sudo apt update
sudo apt install cmake gcc-arm-none-eabi libnewlib-arm-none-eabi build-essential
```

### Build Steps

1. Set the Pico SDK path:

```bash
export PICO_SDK_PATH=~/pico-sdk
```

2. Create and navigate to build directory:

```bash
cd servo_driver_pico_c_sdk
mkdir -p build
cd build
```

3. Configure with CMake:

```bash
cmake ..
```

4. Build the project:

```bash
make -j4
```

5. The output file `main.uf2` will be in the `build/` directory.

### Flashing to Pico

1. Hold the BOOTSEL button on your Pico while connecting it to your computer
2. The Pico will appear as a USB mass storage device
3. Copy the `.uf2` file to the Pico:

```bash
cp main.uf2 /media/$USER/RPI-RP2/
```

## API Reference

### Initialization

```c
bool servo_driver_init(void);
```

Initialize the servo driver. Must be called before using any servo functions.

### Attach/Detach Servos

```c
int servo_attach(uint gpio);
```

Attach a servo to a GPIO pin. Returns servo ID (0-7) or -1 on error.

```c
bool servo_detach(int servo_id);
```

Detach a servo and disable its PWM output.

### Basic Control

```c
bool servo_write_angle(int servo_id, float angle);
```

Set servo to a specific angle (0-180°) immediately.

```c
float servo_read_angle(int servo_id);
```

Read the current angle of the servo.

```c
bool servo_write_microseconds(int servo_id, uint pulse_us);
```

Set servo position using pulse width in microseconds (500-2500µs).

### Smooth Motion Control

```c
bool servo_move_to(int servo_id, float target_angle, float speed_deg_per_sec);
```

Move servo smoothly to target angle at specified speed.

```c
void servo_update_movements(void);
```

Update all servos performing smooth movements. Call this regularly in your main loop (every 10ms recommended).

### Calibration

```c
bool servo_set_pulse_limits(int servo_id, uint min_pulse_us, uint max_pulse_us);
```

Calibrate servo pulse width limits for specific servo models.

### Debugging

```c
void servo_print_status(int servo_id);
void servo_print_all_status(void);
```

Print detailed status information for debugging.

### Demo Functions

```c
void servo_demo_sweep(int servo_id);
void servo_demo_smooth_movement(int servo_id);
```

Built-in demo functions for testing.

## Usage Examples

### Example 1: Simple Position Control

```c
#include "servo.h"

int main() {
    stdio_init_all();
    servo_driver_init();
  
    // Attach servo to GPIO 15
    int servo = servo_attach(15);
  
    // Move to different positions
    servo_write_angle(servo, 0);      // 0 degrees
    sleep_ms(1000);
  
    servo_write_angle(servo, 90);     // 90 degrees
    sleep_ms(1000);
  
    servo_write_angle(servo, 180);    // 180 degrees
    sleep_ms(1000);
  
    return 0;
}
```

### Example 2: Smooth Motion

```c
#include "servo.h"

int main() {
    stdio_init_all();
    servo_driver_init();
  
    int servo = servo_attach(15);
  
    // Move smoothly to 180° at 45°/second
    servo_move_to(servo, 180, 45.0f);
  
    // Keep updating movements in main loop
    while (true) {
        servo_update_movements();
        sleep_ms(10);
    }
  
    return 0;
}
```

### Example 3: Multiple Servos (Robotic Arm)

```c
#include "servo.h"

int main() {
    stdio_init_all();
    servo_driver_init();
  
    // Attach three servos for a simple arm
    int base = servo_attach(15);
    int shoulder = servo_attach(16);
    int elbow = servo_attach(17);
  
    // Move to home position
    servo_move_to(base, 90, 60);
    servo_move_to(shoulder, 45, 60);
    servo_move_to(elbow, 135, 60);
  
    // Update loop
    while (true) {
        servo_update_movements();
        sleep_ms(10);
    }
  
    return 0;
}
```

## Configuration

Default pulse width settings (in `servo.h`):

* Minimum pulse: 500µs (0°)
* Center pulse: 1500µs (90°)
* Maximum pulse: 2500µs (180°)

If your servos have different specifications, use `servo_set_pulse_limits()` to calibrate them.

## Troubleshooting

### Servo jitters or moves erratically

* Ensure common ground between Pico and servo power supply
* Use external power supply for servos
* Check for loose connections
* Try adding capacitors (100µF) near servo power connections

### Servo doesn't move

* Verify GPIO pin supports PWM
* Check servo power supply (5V, sufficient current)
* Use `servo_print_status()` to debug
* Test with `servo_write_microseconds()` directly

### Movement is not smooth

* Call `servo_update_movements()` more frequently (every 10ms)
* Reduce movement speed parameter
* Check for blocking delays in your code

### Serial output not visible

* Connect to serial terminal: `screen /dev/ttyACM0 115200`
* Or use: `minicom -D /dev/ttyACM0 -b 115200`
* Ensure `stdio_init_all()` is called before printing

## Technical Details

* **PWM Frequency** : 50Hz (20ms period)
* **PWM Resolution** : 2MHz effective clock (0.5µs precision)
* **Pulse Width Range** : 500-2500µs (configurable per servo)
* **Max Servos** : 8 (limited by available PWM slices)
* **Angle Range** : 0-180° (float precision)

## License

This project is open source and available for educational and commercial use.

## Contributing

Contributions are welcome! Please feel free to submit issues and pull requests.

## Author

Created for Raspberry Pi Pico servo motor control projects.

## Version

v1.0.0 - Initial release
