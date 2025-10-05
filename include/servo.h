#ifndef SERVO_H
#define SERVO_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"
#include "hardware/gpio.h"

#define MAX_SERVOS 8  // Max PWM slices supported by the pico board
#define SERVO_FREQ 50 // Standard Servo Freq

#define SERVO_MIN_PULSE_US 500  // 0.5ms = 0 deg
#define SERVO_MID_PULSE_US 1500 // 1.5ms = 90 deg
#define SERVO_MAX_PULSE_US 2500 // 2.5ms = 180 deg

#define SERVO_PERIOD_US 20000   // 20ms = 20000us (FIXED TYPO: was PERIOS_US)

#define SERVO_MIN_ANGLE 0.0f
#define SERVO_MAX_ANGLE 180.0f

typedef enum {
    SERVO_STATUS_DISABLED = 0,
    SERVO_STATUS_ENABLED,
    SERVO_STATUS_MOVING,
    SERVO_STATUS_ERROR
} servo_status_t;

typedef struct {
    uint gpio;
    uint slice_num;
    uint channel;
    float current_angle;
    float target_angle;
    servo_status_t status;

    uint min_pulse_us;
    uint max_pulse_us;

    float movement_speed;
    absolute_time_t last_update;
} servo_t;

// FIXED: Made these extern declarations instead of definitions
extern servo_t servos[MAX_SERVOS];
extern bool driver_initialized;

// Core functions
bool servo_driver_init(void);
int servo_attach(uint gpio);
bool servo_detach(int servo_id);

// Control functions
bool servo_write_angle(int servo_id, float angle);
bool servo_write_microseconds(int servo_id, uint pulse_us);
float servo_read_angle(int servo_id);

// Movement functions
bool servo_move_to(int servo_id, float target_angle, float speed_deg_per_sec);
void servo_update_movements(void);

// Calibration and utility
bool servo_set_pulse_limits(int servo_id, uint min_pulse_us, uint max_pulse_us);
void servo_print_status(int servo_id);
void servo_print_all_status(void);

// Demo functions
void servo_demo_sweep(int servo_id);
void servo_demo_smooth_movement(int servo_id);

// Helper functions - REMOVED static from header (can't have static in header)
uint angle_to_pulse_width(int servo_id, float angle);

#endif