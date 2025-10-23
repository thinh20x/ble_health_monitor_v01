#ifndef SENSOR_DATA_COLLECTOR_H
#define SENSOR_DATA_COLLECTOR_H

#include <stdint.h>
#include <zephyr/drivers/sensor.h>

/**
 * @brief Zephyr's standardized sensor value format
 * 
 * struct sensor_value {
 *     int32_t val1;  // Integer part
 *     int32_t val2;  // Fractional part (in micro units: 10^-6)
 * };
 * 
 * Example: Temperature 25.6°C is stored as:
 *   .val1 = 25       (integer: 25)
 *   .val2 = 600000   (fractional: 0.6 = 600000 micro)
 */

/* ========================================================================
 *                          HR/SpO2 Data Structure
 * ======================================================================== */

/**
 * @brief Heart Rate and SpO2 data packet (16 bytes, packed)
 * 
 * This structure is designed for BLE transmission with minimal padding.
 * Total size: 16 bytes
 */
typedef struct __attribute__((packed)) {
    uint8_t  version;     ///< Protocol version (current: 0x01)
    uint8_t  flags;       ///< Data validity flags (see HR_SPO2_FLAG_*)
    uint8_t  hr;          ///< Heart rate (bpm), range: 0-255
    uint8_t  spo2;        ///< SpO2 level (%), range: 0-100
    uint8_t  battery;     ///< Battery level (%), range: 0-100
    uint8_t  sqi;         ///< Signal Quality Index (0-100)
    uint32_t ts;          ///< Unix timestamp (seconds since epoch)
    uint32_t seq;         ///< Sequence number for packet ordering
    uint16_t crc;         ///< CRC-16 checksum (optional, 0 if unused)
} hr_spo2_t;

/* HR/SpO2 flags bit definitions */
#define HR_SPO2_FLAG_HR_VALID    (1U << 0)  ///< Heart rate data is valid
#define HR_SPO2_FLAG_SPO2_VALID  (1U << 1)  ///< SpO2 data is valid
#define HR_SPO2_FLAG_BATT_VALID  (1U << 2)  ///< Battery level is valid
#define HR_SPO2_FLAG_SQI_VALID   (1U << 3)  ///< SQI data is valid

/* HR/SpO2 version */
#define HR_SPO2_VERSION_1        0x01

/* ========================================================================
 *                          Combined Sensor Readings
 * ======================================================================== */

/**
 * @brief Complete sensor data from all peripherals
 * 
 * This structure holds readings from:
 * - BME688: Environmental sensor (temp, pressure, humidity, gas)
 * - BMI270: Motion sensor (accelerometer, gyroscope)
 * 
 * Note: This struct is NOT packed to maintain Zephyr alignment requirements
 */
typedef struct {
    /* Environmental data (BME688) */
    struct sensor_value temp;      ///< Temperature (°C)
    struct sensor_value press;     ///< Pressure (kPa)
    struct sensor_value humidity;  ///< Relative humidity (%)
    struct sensor_value gas_res;   ///< Gas resistance (Ohms)
    
    /* Motion data (BMI270) */
    struct sensor_value acc[3];    ///< Acceleration [X, Y, Z] (m/s²)
    struct sensor_value gyr[3];    ///< Angular velocity [X, Y, Z] (rad/s)
} sensorsreadings;

/* ========================================================================
 *                          Function Prototypes (if needed)
 * ======================================================================== */

#ifdef __cplusplus
extern "C" {
#endif

// Add function declarations here if needed
// Example:
// int sensor_data_collector_init(void);
// int sensor_read_all(sensorsreadings *data);

#ifdef __cplusplus
}
#endif

#endif // SENSOR_DATA_COLLECTOR_H