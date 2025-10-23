#ifndef CRC16_H
#define CRC16_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "sensor_data_collector.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Calculate CRC-16 checksum (Modbus variant)
 * 
 * @param data Pointer to data buffer
 * @param len Length of data in bytes
 * @return CRC-16 checksum
 */
uint16_t crc16_calculate(const uint8_t *data, size_t len);

/**
 * @brief Calculate CRC for hr_spo2_t structure
 * 
 * @param data Pointer to hr_spo2_t structure
 * @return CRC-16 checksum
 */
uint16_t hr_spo2_calculate_crc(const hr_spo2_t *data);

/**
 * @brief Verify CRC of hr_spo2_t structure
 * 
 * @param data Pointer to hr_spo2_t structure
 * @return true if CRC is valid, false otherwise
 */
bool hr_spo2_verify_crc(const hr_spo2_t *data);

#ifdef __cplusplus
}
#endif

#endif // CRC16_H