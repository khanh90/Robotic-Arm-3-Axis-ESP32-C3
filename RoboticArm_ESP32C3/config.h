#pragma once

// ============================================================================
// Wi-Fi Configuration
// ============================================================================
// Leave WIFI_SSID as "YOUR_WIFI_SSID" to boot directly into Access Point mode.
#define WIFI_SSID               "YOUR_WIFI_SSID"
#define WIFI_PASSWORD           "YOUR_WIFI_PASSWORD"
#define WIFI_CONNECT_TIMEOUT_MS 15000

// Fallback Access Point (used if STA connection fails or SSID is not set)
#define AP_SSID                 "RoboticArm-C3"
#define AP_PASSWORD             "12345678"

// mDNS hostname -> access via http://robotic-arm.local
#define MDNS_HOSTNAME           "robotic-arm"

// ESP32-C3 SuperMini Wi-Fi fix:
// Many ESP32-C3 SuperMini boards have a compact ceramic antenna that struggles
// at max TX power (20 dBm). Setting TX power to 8.5 dBm significantly improves
// Wi-Fi stability and connection reliability on SuperMini boards.
// Set to 0 if you use an external antenna or DevKitM-1 and want full TX power.
#define ESP32C3_SUPERMINI_WIFI_FIX 1

// ============================================================================
// ESP32-C3 Safe GPIO Pinout
// ============================================================================
// IMPORTANT: On ESP32-C3, do NOT use GPIO 12-17 (internal SPI flash),
// GPIO 2/8/9 (strapping pins), or GPIO 18-19 (USB D-/D+).
// GPIO 4, 5, 6, 7 are safe, PWM-capable, and available on ESP32-C3 SuperMini,
// DevKitM-1, LuatOS ESP32-C3, and XIAO ESP32-C3.
#define PIN_SERVO_BASE          4   // Servo 1: Base rotation (Xoay đế)
#define PIN_SERVO_JOINT1        5   // Servo 2: First joint / pitch (Khớp 1)
#define PIN_SERVO_JOINT2        6   // Servo 3: Second joint / reach (Khớp 2)
#define PIN_SERVO_CLAW          7   // Servo 4: Claw / gripper (Kẹp gắp)

// Optional status LED (GPIO 8 is onboard LED on ESP32-C3 SuperMini, active LOW)
// Set to -1 to disable.
#define PIN_STATUS_LED          8
#define STATUS_LED_ACTIVE_LOW   1

// ============================================================================
// Servo Calibration & Motion Settings (SG90 / MG90S)
// ============================================================================
#define SERVO_FREQ_HZ           50
#define SERVO_MIN_US            500
#define SERVO_MAX_US            2400

// Per-axis angle limits (adjust to prevent mechanical collision)
#define SERVO1_MIN_ANGLE        0
#define SERVO1_MAX_ANGLE        180
#define SERVO1_HOME_ANGLE       90

#define SERVO2_MIN_ANGLE        0
#define SERVO2_MAX_ANGLE        180
#define SERVO2_HOME_ANGLE       90

#define SERVO3_MIN_ANGLE        0
#define SERVO3_MAX_ANGLE        180
#define SERVO3_HOME_ANGLE       90

#define SERVO4_MIN_ANGLE        0
#define SERVO4_MAX_ANGLE        180
#define SERVO4_HOME_ANGLE       90

// Default step interval in milliseconds (lower = faster, higher = smoother)
#define DEFAULT_STEP_DELAY_MS   10
#define MIN_STEP_DELAY_MS       1
#define MAX_STEP_DELAY_MS       50
