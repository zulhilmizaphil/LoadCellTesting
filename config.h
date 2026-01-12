#ifndef CONFIG_H
#define CONFIG_H

/**
 * LoadCellTesting Configuration Header
 * This file contains all tunable parameters for load cell testing
 * Modify values here for easy live editing without changing main sketch
 * Last Updated: 2026-01-12 22:33:26 UTC
 */

// ==================== LOAD CELL CONFIGURATION ====================

// HX711 Digital pin connections
#define DOUT_PIN 4                    // Data output pin from HX711
#define CLK_PIN 5                     // Clock pin for HX711

// Load cell calibration parameters
#define CALIBRATION_FACTOR 430.0      // Scale factor (scale.get_units() per gram)
#define KNOWN_WEIGHT 1000.0           // Known weight for calibration (grams)

// ==================== SERIAL COMMUNICATION ====================

// Serial baud rate
#define SERIAL_BAUD_RATE 9600         // Communication speed with serial monitor

// Serial output options
#define ENABLE_SERIAL_OUTPUT true     // Enable/disable serial output
#define SERIAL_PRINT_INTERVAL 500     // Interval between serial prints (milliseconds)

// ==================== MEASUREMENT PARAMETERS ====================

// Sampling configuration
#define SAMPLE_RATE 10                // Number of samples to average per reading
#define SAMPLE_DELAY 10               // Delay between samples (milliseconds)

// Reading update interval
#define MEASUREMENT_INTERVAL 1000     // How often to update readings (milliseconds)

// Tare/zero settings
#define AUTO_TARE_ON_STARTUP true     // Automatically tare on startup
#define TARE_SAMPLES 20               // Number of samples to use for taring

// ==================== FILTERING & STABILITY ====================

// Moving average filter
#define ENABLE_MOVING_AVERAGE true    // Enable/disable moving average filtering
#define MOVING_AVERAGE_WINDOW 5       // Number of readings to average

// Stability threshold
#define STABILITY_THRESHOLD 2.0       // Weight difference threshold for stability (grams)
#define STABILITY_DURATION 2000       // Duration to maintain threshold (milliseconds)

// ==================== DISPLAY & OUTPUT ====================

// Data precision
#define DECIMAL_PLACES 2              // Number of decimal places to display
#define WEIGHT_UNIT "g"               // Unit of weight (g, kg, oz, lb, etc.)

// Alert thresholds
#define MAX_WEIGHT_THRESHOLD 5000.0   // Maximum weight alert threshold (grams)
#define MIN_WEIGHT_THRESHOLD 0.5      // Minimum weight alert threshold (grams)
#define ENABLE_WEIGHT_ALERTS true     // Enable/disable weight threshold alerts

// ==================== CALIBRATION MODE ====================

// Calibration settings
#define CALIBRATION_MODE false        // Set to true to enable calibration mode
#define CALIBRATION_PROMPT_INTERVAL 5000  // Prompt interval during calibration (ms)

// ==================== DEBUG OPTIONS ====================

// Debug output
#define ENABLE_DEBUG_MODE false       // Enable/disable debug output
#define DEBUG_PRINT_INTERVAL 2000     // Debug information print interval (milliseconds)

// ==================== TIMING CONSTANTS ====================

// Power management
#define IDLE_TIMEOUT 60000            // Idle timeout before sleep mode (milliseconds)
#define POWER_DOWN_MODE true          // Enable/disable power-down mode

#endif // CONFIG_H
