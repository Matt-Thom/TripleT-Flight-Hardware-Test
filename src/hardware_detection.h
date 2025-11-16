/**
 * @file hardware_detection.h
 * @brief Automatic hardware detection and enumeration
 */

#ifndef HARDWARE_DETECTION_H
#define HARDWARE_DETECTION_H

#include "config.h"

struct DetectedHardware {
    bool icm20948_detected;
    uint8_t icm20948_addr;
    
    bool kx134_detected;
    uint8_t kx134_addr;
    
    bool ms5611_detected;
    uint8_t ms5611_addr;
    
    bool gps_detected;
    
    bool sd_card_detected;
    
    bool neopixel_detected;
    bool buzzer_detected;
    bool pyro_channels_detected;
    bool servos_detected;
};

class HardwareDetector {
public:
    /**
     * @brief Initialize detection (I2C, Serial ports, etc.)
     */
    static void initialize();
    
    /**
     * @brief Scan all hardware
     * @return Structure containing detected hardware info
     */
    static DetectedHardware scanAllHardware();
    
    /**
     * @brief Scan I2C bus and identify sensors
     * @return Number of I2C devices found
     */
    static int scanI2CBus();
    
    /**
     * @brief Check for GPS on Serial1
     * @return true if GPS responds
     */
    static bool detectGPS();
    
    /**
     * @brief Check SD card availability
     * @return true if SD card present
     */
    static bool detectSDCard();
    
    /**
     * @brief Verify digital I/O pins are functional
     * @return true if all pins respond
     */
    static bool detectDigitalIO();
    
    /**
     * @brief Print detection results
     */
    static void printDetectionResults(const DetectedHardware& hw);

private:
    HardwareDetector();  // Utility class
    
    static I2CDevice i2c_devices[];
    static int i2c_device_count;
};

#endif  // HARDWARE_DETECTION_H

