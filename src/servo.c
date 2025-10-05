#include "include/servo.h"


servo_t servos[MAX_SERVOS];
bool driver_initialized = false;

bool servo_driver_init(void) {
    if (driver_initialized)
        return true;
        
    printf("[INIT] Starting servo driver...\n");
    
    for (int i = 0; i < MAX_SERVOS; i++) {
        servos[i].status = SERVO_STATUS_DISABLED;
        servos[i].gpio = 255;
        servos[i].current_angle = 0.0f;          
        servos[i].target_angle = 0.0f;           
        servos[i].min_pulse_us = SERVO_MIN_PULSE_US;
        servos[i].max_pulse_us = SERVO_MAX_PULSE_US;
        servos[i].movement_speed = 180.0f;      S 
    }

    driver_initialized = true;
    printf("[INIT] Servo driver initialized\n");

    return true;
}

int servo_attach(uint gpio) {
    if (!driver_initialized) {
        printf("[WARNING] Driver not initialized! Initializing...\n");
        servo_driver_init();
    }

    int servo_id = -1;

    for (int i = 0; i < MAX_SERVOS; i++) {
        if (servos[i].status == SERVO_STATUS_DISABLED) {
            servo_id = i;
            break;
        }
    }

    if (servo_id == -1) {
        printf("[ERROR] No free servo slots!\n");
        return -1;
    }

    if (gpio > 28) {
        printf("[ERROR] Invalid GPIO pin %d\n", gpio);
        return -1;
    }
    
    // Configure GPIO for PWM
    gpio_set_function(gpio, GPIO_FUNC_PWM);
    
    // Get PWM slice and channel
    uint slice_num = pwm_gpio_to_slice_num(gpio);
    uint channel = pwm_gpio_to_channel(gpio);
    
    // Configure PWM for servo control
    // 50Hz = 20ms period
    // System clock = 125MHz, so we need: 125MHz / (wrap+1) / div = 50Hz
    // Using wrap = 39999 and div = 62.5: 125MHz / 40000 / 62.5 = 50Hz
    pwm_set_clkdiv(slice_num, 62.5f);
    pwm_set_wrap(slice_num, 39999); // 40000 cycles = 20ms at 2MHz

    servos[servo_id].gpio = gpio;
    servos[servo_id].slice_num = slice_num;
    servos[servo_id].channel = channel;
    servos[servo_id].current_angle = 0.0f;       // FIXED: Start at 0 degrees
    servos[servo_id].target_angle = 0.0f;        // FIXED: Start at 0 degrees
    servos[servo_id].status = SERVO_STATUS_ENABLED;
    servos[servo_id].last_update = get_absolute_time();

    // Set initial position (0 degrees) - FIXED: was 90 degrees
    servo_write_angle(servo_id, 0.0f);

    pwm_set_enabled(slice_num, true);

    printf("[ATTACH] Servo %d attached to GPIO %d (slice %d, channel %c)\n",
            servo_id, gpio, slice_num, channel ? 'B' : 'A');

    return servo_id;        
}

bool servo_detach(int servo_id) {
    if (servo_id < 0 || servo_id >= MAX_SERVOS) {
        printf("[ERROR] Invalid SERVO ID\n");  // FIXED: Added newline
        return false;
    }

    if (servos[servo_id].status == SERVO_STATUS_DISABLED) {
        return true;
    }

    // FIXED: Actually disable PWM output
    pwm_set_gpio_level(servos[servo_id].gpio, 0);
    pwm_set_enabled(servos[servo_id].slice_num, false);

    servos[servo_id].status = SERVO_STATUS_DISABLED;
    servos[servo_id].gpio = 255;
    
    printf("[DETACH] Servo %d detached\n", servo_id);
    return true;
}

// FIXED: Removed static inline from implementation, made it regular function
uint angle_to_pulse_width(int servo_id, float angle) {
    if (servo_id < 0 || servo_id >= MAX_SERVOS) return 0;
    
    // Clamp angle
    if (angle < SERVO_MIN_ANGLE) angle = SERVO_MIN_ANGLE;
    if (angle > SERVO_MAX_ANGLE) angle = SERVO_MAX_ANGLE;
    
    // Convert angle to pulse width
    float pulse_range = servos[servo_id].max_pulse_us - servos[servo_id].min_pulse_us;
    uint pulse_us = servos[servo_id].min_pulse_us + (angle / 180.0f) * pulse_range;
    
    // Convert microseconds to PWM cycles
    // At 2MHz clock (125MHz / 62.5), 1us = 2 cycles
    uint pulse_cycles = pulse_us * 2;
    
    return pulse_cycles;
}

bool servo_write_angle(int servo_id, float angle) {
    if (servo_id < 0 || servo_id >= MAX_SERVOS) {
        printf("[ERROR] Invalid servo ID: %d\n", servo_id);  // FIXED: Better error message
        return false;
    }
    
    if (servos[servo_id].status == SERVO_STATUS_DISABLED) {
        printf("[ERROR] Servo %d not attached\n", servo_id);
        return false;
    }
    
    // Clamp angle
    if (angle < SERVO_MIN_ANGLE) angle = SERVO_MIN_ANGLE;
    if (angle > SERVO_MAX_ANGLE) angle = SERVO_MAX_ANGLE;
    
    // Convert angle to PWM duty cycle
    uint pulse_width = angle_to_pulse_width(servo_id, angle);
    
    // Set PWM level
    pwm_set_gpio_level(servos[servo_id].gpio, pulse_width);
    
    // Update current angle
    servos[servo_id].current_angle = angle;
    servos[servo_id].target_angle = angle;
    
    return true;
}

bool servo_write_microseconds(int servo_id, uint pulse_us) {
    if (servo_id < 0 || servo_id >= MAX_SERVOS) {
        printf("[ERROR] Invalid servo ID: %d\n", servo_id);
        return false;
    }
    
    if (servos[servo_id].status == SERVO_STATUS_DISABLED) {
        printf("[ERROR] Servo %d not attached\n", servo_id);
        return false;
    }
    
    // Clamp pulse width
    if (pulse_us < 500) pulse_us = 500;
    if (pulse_us > 2500) pulse_us = 2500;
    
    // Convert to PWM cycles (2MHz clock = 2 cycles per microsecond)
    uint pulse_cycles = pulse_us * 2;
    
    // Set PWM level
    pwm_set_gpio_level(servos[servo_id].gpio, pulse_cycles);
    
    // Update angle based on pulse width
    float angle = ((float)(pulse_us - servos[servo_id].min_pulse_us) / 
                   (servos[servo_id].max_pulse_us - servos[servo_id].min_pulse_us)) * 180.0f;
    servos[servo_id].current_angle = angle;
    servos[servo_id].target_angle = angle;
    
    return true;
}

float servo_read_angle(int servo_id) {
    if (servo_id < 0 || servo_id >= MAX_SERVOS) {
        return -1.0f;
    }
    
    return servos[servo_id].current_angle;
}

bool servo_move_to(int servo_id, float target_angle, float speed_deg_per_sec) {
    if (servo_id < 0 || servo_id >= MAX_SERVOS) {
        printf("[ERROR] Invalid servo ID: %d\n", servo_id);
        return false;
    }
    
    if (servos[servo_id].status == SERVO_STATUS_DISABLED) {
        printf("[ERROR] Servo %d not attached\n", servo_id);
        return false;
    }
    
    // Clamp target angle
    if (target_angle < SERVO_MIN_ANGLE) target_angle = SERVO_MIN_ANGLE;
    if (target_angle > SERVO_MAX_ANGLE) target_angle = SERVO_MAX_ANGLE;
    
    servos[servo_id].target_angle = target_angle;
    servos[servo_id].movement_speed = speed_deg_per_sec;
    servos[servo_id].status = SERVO_STATUS_MOVING;
    servos[servo_id].last_update = get_absolute_time();
    
    printf("[MOVE] Servo %d moving to %.1f° at %.1f°/s\n", 
           servo_id, target_angle, speed_deg_per_sec);
    
    return true;
}

void servo_update_movements(void) {
    absolute_time_t current_time = get_absolute_time();
    
    for (int i = 0; i < MAX_SERVOS; i++) {
        if (servos[i].status != SERVO_STATUS_MOVING) {
            continue;
        }
        
        // Calculate time delta
        int64_t delta_us = absolute_time_diff_us(servos[i].last_update, current_time);
        float delta_sec = delta_us / 1000000.0f;
        
        // Calculate movement step
        float angle_diff = servos[i].target_angle - servos[i].current_angle;
        float max_step = servos[i].movement_speed * delta_sec;
        
        if (fabsf(angle_diff) <= max_step) {
            // Reached target
            servos[i].current_angle = servos[i].target_angle;
            servos[i].status = SERVO_STATUS_ENABLED;
            printf("[MOVE] Servo %d reached target: %.1f°\n", i, servos[i].current_angle);
        } else {
            // Move towards target
            if (angle_diff > 0) {
                servos[i].current_angle += max_step;
            } else {
                servos[i].current_angle -= max_step;
            }
        }
        
        // Update PWM
        servo_write_angle(i, servos[i].current_angle);
        servos[i].last_update = current_time;
    }
}

// CALIBRATION FUNCTIONS

bool servo_set_pulse_limits(int servo_id, uint min_pulse_us, uint max_pulse_us) {
    if (servo_id < 0 || servo_id >= MAX_SERVOS) {
        printf("[ERROR] Invalid servo ID: %d\n", servo_id);
        return false;
    }
    
    if (min_pulse_us >= max_pulse_us || min_pulse_us < 200 || max_pulse_us > 3000) {
        printf("[ERROR] Invalid pulse limits: %d-%d µs\n", min_pulse_us, max_pulse_us);
        return false;
    }
    
    servos[servo_id].min_pulse_us = min_pulse_us;
    servos[servo_id].max_pulse_us = max_pulse_us;
    
    printf("[CALIBRATE] Servo %d calibrated: %d-%d microseconds\n", 
           servo_id, min_pulse_us, max_pulse_us);
    return true;
}

// UTILITY FUNCTIONS

void servo_print_status(int servo_id) {
    if (servo_id < 0 || servo_id >= MAX_SERVOS) {
        printf("[ERROR] Invalid servo ID: %d\n", servo_id);
        return;
    }
    
    servo_t *s = &servos[servo_id];
    
    printf("=== Servo %d Status ===\n", servo_id);
    printf("  GPIO: %d\n", s->gpio);
    printf("  Status: %s\n", 
           s->status == SERVO_STATUS_DISABLED ? "Disabled" :
           s->status == SERVO_STATUS_ENABLED ? "Enabled" :
           s->status == SERVO_STATUS_MOVING ? "Moving" : "Error");
    printf("  Current Angle: %.1f°\n", s->current_angle);
    printf("  Target Angle: %.1f°\n", s->target_angle);
    printf("  Pulse Range: %d-%d µs\n", s->min_pulse_us, s->max_pulse_us);
    printf("  Movement Speed: %.1f°/s\n", s->movement_speed);
    printf("  PWM Slice: %d, Channel: %c\n", s->slice_num, s->channel ? 'B' : 'A');
}

void servo_print_all_status(void) {
    printf("=== All Servo Status ===\n");
    int active_servos = 0;
    
    for (int i = 0; i < MAX_SERVOS; i++) {
        if (servos[i].status != SERVO_STATUS_DISABLED) {
            servo_print_status(i);
            printf("\n");
            active_servos++;
        }
    }
    
    if (active_servos == 0) {
        printf("No active servos\n");
    }
}

// DEMO FUNCTIONS

void servo_demo_sweep(int servo_id) {
    printf("[DEMO] Servo %d sweep demo\n", servo_id);
    
    for (int cycle = 0; cycle < 3; cycle++) {
        printf("Cycle %d: 0° -> 180° -> 90°\n", cycle + 1);
        
        servo_write_angle(servo_id, 0);
        sleep_ms(1000);
        
        servo_write_angle(servo_id, 180);
        sleep_ms(1000);
        
        servo_write_angle(servo_id, 90);
        sleep_ms(1000);
    }
    
    printf("[DEMO] Sweep demo completed\n");
}

void servo_demo_smooth_movement(int servo_id) {
    printf("[DEMO] Servo %d smooth movement demo\n", servo_id);
    
    float positions[] = {0, 45, 90, 135, 180, 90};
    int num_positions = sizeof(positions) / sizeof(positions[0]);
    
    for (int i = 0; i < num_positions; i++) {
        printf("Moving to %.0f° at 45°/sec\n", positions[i]);
        servo_move_to(servo_id, positions[i], 45.0f);
        
        // Wait for movement to complete
        while (servos[servo_id].status == SERVO_STATUS_MOVING) {
            servo_update_movements();
            sleep_ms(10);
        }
        
        sleep_ms(500); // Pause at position
    }
    
    printf("[DEMO] Smooth movement demo completed\n");
}
