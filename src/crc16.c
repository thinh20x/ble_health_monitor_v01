/**
 * @file crc16.c
 * @brief CRC-16 calculation utilities
 */

#include "crc16.h"

uint16_t crc16_calculate(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFF;
    
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 0x0001) {
                crc = (crc >> 1) ^ 0xA001;  // Polynomial for Modbus CRC-16
            } else {
                crc >>= 1;
            }
        }
    }
    
    return crc;
}

uint16_t hr_spo2_calculate_crc(const hr_spo2_t *data)
{
    // CRC tính trên toàn bộ struct trừ trường crc
    size_t crc_offset = offsetof(hr_spo2_t, crc);
    return crc16_calculate((const uint8_t *)data, crc_offset);
}

bool hr_spo2_verify_crc(const hr_spo2_t *data)
{
    uint16_t calculated = hr_spo2_calculate_crc(data);
    return (calculated == data->crc);
}