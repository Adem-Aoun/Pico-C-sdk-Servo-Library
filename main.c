#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"
#include "hardware/gpio.h"
#include "servo.h"

// Servo GPIO pin definitions
#define SERVO_Q0 15
#define SERVO_Q1 16
#define SERVO_Q2 17

int main() {
    stdio_init_all();
    sleep_ms(2000);
    
    printf("\n=== Pico Servo Driver ===\n\n");
    
    // Initialize servo driver
    if (!servo_driver_init()) {
        printf("[ERROR] Failed to initialize servo driver\n");
        return -1;
    }
    
    // Attach servos using macros
    printf("[SETUP] Attaching servos...\n");
    
    int servo_q0_id = servo_attach(SERVO_Q0);  // GPIO 15
    if (servo_q0_id < 0) {
        printf("[ERROR] Failed to attach servo Q0 to GPIO %d\n", SERVO_Q0);
        return -1;
    }
    printf("[ATTACH] Servo Q0 attached with ID: %d (GPIO %d)\n", servo_q0_id, SERVO_Q0);
    
    int servo_q1_id = servo_attach(SERVO_Q1);  // GPIO 16
    if (servo_q1_id < 0) {
        printf("[ERROR] Failed to attach servo Q1 to GPIO %d\n", SERVO_Q1);
        return -1;
    }
    printf("[ATTACH] Servo Q1 attached with ID: %d (GPIO %d)\n", servo_q1_id, SERVO_Q1);
    
    int servo_q2_id = servo_attach(SERVO_Q2);  // GPIO 17
    if (servo_q2_id < 0) {
        printf("[ERROR] Failed to attach servo Q2 to GPIO %d\n", SERVO_Q2);
        return -1;
    }
    printf("[ATTACH] Servo Q2 attached with ID: %d (GPIO %d)\n", servo_q2_id, SERVO_Q2);
    
    // Print status of all servos
    printf("\n=== Initial Status ===\n");
    servo_print_all_status();
    
    sleep_ms(2000);
    
    // Demo 1: Individual servo control
    printf("\n=== Demo 1: Individual Servo Control ===\n");
    
    printf("Testing Q0 (GPIO %d):\n", SERVO_Q0);
    servo_write_angle(servo_q0_id, 0);
    sleep_ms(1000);
    servo_write_angle(servo_q0_id, 90);
    sleep_ms(1000);
    servo_write_angle(servo_q0_id, 180);
    sleep_ms(1000);
    servo_write_angle(servo_q0_id, 0);  // Return to 0
    
    printf("Testing Q1 (GPIO %d):\n", SERVO_Q1);
    servo_write_angle(servo_q1_id, 0);
    sleep_ms(1000);
    servo_write_angle(servo_q1_id, 90);
    sleep_ms(1000);
    servo_write_angle(servo_q1_id, 180);
    sleep_ms(1000);
    servo_write_angle(servo_q1_id, 0);  // Return to 0
    
    printf("Testing Q2 (GPIO %d):\n", SERVO_Q2);
    servo_write_angle(servo_q2_id, 0);
    sleep_ms(1000);
    servo_write_angle(servo_q2_id, 90);
    sleep_ms(1000);
    servo_write_angle(servo_q2_id, 180);
    sleep_ms(1000);
    servo_write_angle(servo_q2_id, 0);  // Return to 0
    
    sleep_ms(1000);
    
    // Demo 2: Synchronized movement
    printf("\n=== Demo 2: Synchronized Movement ===\n");
    printf("Moving all servos to different positions simultaneously...\n");
    
    servo_write_angle(servo_q0_id, 45);   // Q0 to 45°
    servo_write_angle(servo_q1_id, 90);   // Q1 to 90°
    servo_write_angle(servo_q2_id, 135);  // Q2 to 135°
    
    sleep_ms(2000);
    
    printf("Moving all servos back to 0°...\n");
    servo_write_angle(servo_q0_id, 0);
    servo_write_angle(servo_q1_id, 0);
    servo_write_angle(servo_q2_id, 0);
    
    sleep_ms(2000);
    
    // Demo 3: Smooth movement
    printf("\n=== Demo 3: Smooth Movement ===\n");
    printf("Q0: Smooth movement from 0° to 180°\n");
    servo_move_to(servo_q0_id, 180, 45.0f);  // 45°/sec
    
    printf("Q1: Smooth movement from 0° to 90°\n");
    servo_move_to(servo_q1_id, 90, 30.0f);   // 30°/sec
    
    printf("Q2: Smooth movement from 0° to 45°\n");
    servo_move_to(servo_q2_id, 45, 60.0f);   // 60°/sec
    
    // Wait for all movements to complete
    bool all_stopped = false;
    while (!all_stopped) {
        servo_update_movements();
        
        // Check if all servos reached their targets
        all_stopped = (servo_read_angle(servo_q0_id) >= 179.0f) &&  // Close to 180°
                     (servo_read_angle(servo_q1_id) >= 89.0f) &&    // Close to 90°
                     (servo_read_angle(servo_q2_id) >= 44.0f);      // Close to 45°
        
        sleep_ms(10);
    }
    
    printf("All servos reached their targets!\n");
    servo_print_all_status();
    
    sleep_ms(2000);
    
    // Demo 4: Robotic arm sequence (example)
    printf("\n=== Demo 4: Robotic Arm Sequence ===\n");
    printf("Simulating a pick-and-place operation...\n");
    
    // Home position
    printf("Moving to home position...\n");
    servo_move_to(servo_q0_id, 90, 90);   // Base center
    servo_move_to(servo_q1_id, 45, 90);   // Shoulder up
    servo_move_to(servo_q2_id, 135, 90);  // Elbow bent
    
    // Wait for completion
    while (servo_read_angle(servo_q0_id) < 89.0f || 
           servo_read_angle(servo_q1_id) < 44.0f ||
           servo_read_angle(servo_q2_id) < 134.0f) {
        servo_update_movements();
        sleep_ms(10);
    }
    
    sleep_ms(1000);
    
    // Reach position
    printf("Reaching for object...\n");
    servo_move_to(servo_q0_id, 45, 60);   // Base left
    servo_move_to(servo_q1_id, 90, 60);   // Shoulder down
    servo_move_to(servo_q2_id, 90, 60);   // Elbow straight
    
    // Wait for completion
    while (servo_read_angle(servo_q0_id) > 46.0f || 
           servo_read_angle(servo_q1_id) < 89.0f ||
           servo_read_angle(servo_q2_id) > 91.0f) {
        servo_update_movements();
        sleep_ms(10);
    }
    
    sleep_ms(1000);
    
    // Return to home
    printf("Returning to home...\n");
    servo_move_to(servo_q0_id, 90, 90);
    servo_move_to(servo_q1_id, 45, 90);
    servo_move_to(servo_q2_id, 135, 90);
    
    // Wait for completion
    while (servo_read_angle(servo_q0_id) < 89.0f || 
           servo_read_angle(servo_q1_id) > 46.0f ||
           servo_read_angle(servo_q2_id) < 134.0f) {
        servo_update_movements();
        sleep_ms(10);
    }
    
    printf("Sequence completed!\n");
    
    // Demo 5: Interactive control loop
    printf("\n=== Demo 5: Continuous Operation ===\n");
    printf("Servo driver running continuously...\n");
    printf("All servos will slowly sweep back and forth\n");
    printf("Press Ctrl+C to stop\n");
    
    // Continuous sweep pattern
    float q0_target = 0, q1_target = 0, q2_target = 0;
    float q0_dir = 1, q1_dir = 1, q2_dir = 1;
    int counter = 0;
    
    while (true) {
        // Update smooth movements
        servo_update_movements();
        
        // Every 100 iterations (~1 second), change targets
        if (counter++ >= 100) {
            counter = 0;
            
            // Q0: 0° to 180° sweep
            q0_target += q0_dir * 45;
            if (q0_target >= 180) { q0_target = 180; q0_dir = -1; }
            if (q0_target <= 0) { q0_target = 0; q0_dir = 1; }
            
            // Q1: 30° to 150° sweep
            q1_target += q1_dir * 30;
            if (q1_target >= 150) { q1_target = 150; q1_dir = -1; }
            if (q1_target <= 30) { q1_target = 30; q1_dir = 1; }
            
            // Q2: 45° to 135° sweep
            q2_target += q2_dir * 30;
            if (q2_target >= 135) { q2_target = 135; q2_dir = -1; }
            if (q2_target <= 45) { q2_target = 45; q2_dir = 1; }
            
            // Set new targets
            servo_move_to(servo_q0_id, q0_target, 30);
            servo_move_to(servo_q1_id, q1_target, 20);
            servo_move_to(servo_q2_id, q2_target, 25);
            
            // Print current positions
            printf("Targets: Q0=%.0f° Q1=%.0f° Q2=%.0f° | ", 
                   q0_target, q1_target, q2_target);
            printf("Current: Q0=%.1f° Q1=%.1f° Q2=%.1f°\n",
                   servo_read_angle(servo_q0_id),
                   servo_read_angle(servo_q1_id),
                   servo_read_angle(servo_q2_id));
        }
        
        sleep_ms(10);
    }
    
    return 0;
}