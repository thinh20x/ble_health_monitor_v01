#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/sensor.h>
#include "sensor_data_collector.h"

#define SENSOR_THREAD_PRIORITY 7

#define SENSOR_THREAD_STACKSIZE 1024

#ifdef CONFIG_SIMULATED_SENSOR

static const struct device *get_simulated_sensor(void)
{
    const struct device *const dev = DEVICE_DT_GET(DT_NODELABEL(sensor_sim));

    if (dev == NULL) {
        /* No such node, or the node does not have status "okay". */
        printk("\nError: no device found.\n");
        return NULL;
    }

    if (!device_is_ready(dev)) {
        printk("\nError: Device \"%s\" is not ready; "
               "check the driver initialization logs for errors.\n",
               dev->name);
        return NULL;
    }

    printk("Found device \"%s\", getting sensor data\n", dev->name);
    return dev;
}

#else

/**
 * @brief Lấy thiết bị cảm biến BME688 từ Device Tree.
 *
 * Node tương ứng trong device tree:
 *   bme688: bme688@76 {
 *       compatible = "bosch,bme688";
 *       reg = <0x76>;
 *       status = "okay";
 *   };
 */
static const struct device *get_bme688_sensor(void)
{
    // Lấy đối tượng device từ node có label "bme688"
    const struct device *const dev = DEVICE_DT_GET(DT_NODELABEL(bme688));

    if (dev == NULL) {
        /* Không có node hoặc node không có status = "okay" */
        printk("\nError: no device found.\n");
        return NULL;
    }

    if (!device_is_ready(dev)) {
        printk("\nError: Device \"%s\" is not ready; "
               "check the driver initialization logs for errors.\n",
               dev->name);
        return NULL;
    }

    printk("Found device \"%s\", getting sensor data\n", dev->name);
    return dev;
}

static const struct device *get_bmi270_sensor(void)
{
    /* Lấy thiết bị từ Device Tree với label "bmi270" */
    const struct device *const dev = DEVICE_DT_GET(DT_NODELABEL(bmi270));

    struct sensor_value full_scale;
    struct sensor_value sampling_freq;
    struct sensor_value oversampling;

    /* Kiểm tra sự tồn tại của thiết bị */
    if (dev == NULL) {
        printk("\nError: no device found.\n");
        return NULL;
    }

    /* Kiểm tra thiết bị đã sẵn sàng hay chưa */
    if (!device_is_ready(dev)) {
        printk("\nError: Device \"%s\" is not ready; "
               "check the driver initialization logs for errors.\n",
               dev->name);
        return NULL;
    }

    /* ============================================================
     *   Cấu hình cảm biến BMI270
     *   1. Thiết lập thang đo (full scale)
     *   2. Tần số lấy mẫu (sampling frequency)
     *   3. Chế độ oversampling
     * ============================================================ */

    /* --- Cấu hình cho cảm biến gia tốc (Accelerometer) --- */
    /* Đơn vị G (thay vì m/s^2 để tránh mất độ chính xác) */
    full_scale.val1 = 2;   /* ±2G range */
    full_scale.val2 = 0;

    sampling_freq.val1 = 100;  /* 100 Hz: chế độ hiệu năng cao */
    sampling_freq.val2 = 0;

    oversampling.val1 = 1;  /* Chế độ normal */
    oversampling.val2 = 0;

    /* Thiết lập các thuộc tính cảm biến gia tốc */
    sensor_attr_set(dev, SENSOR_CHAN_ACCEL_XYZ,
                    SENSOR_ATTR_FULL_SCALE, &full_scale);

    sensor_attr_set(dev, SENSOR_CHAN_ACCEL_XYZ,
                    SENSOR_ATTR_OVERSAMPLING, &oversampling);

    /* Set sampling frequency cuối cùng (ảnh hưởng đến power mode) */
    sensor_attr_set(dev, SENSOR_CHAN_ACCEL_XYZ,
                    SENSOR_ATTR_SAMPLING_FREQUENCY, &sampling_freq);

    /* --- Cấu hình cho cảm biến con quay hồi chuyển (Gyroscope) --- */
    full_scale.val1 = 500;   /* ±500 dps (degrees per second) */
    full_scale.val2 = 0;

    sampling_freq.val1 = 100; /* 100 Hz: hiệu năng cao */
    sampling_freq.val2 = 0;

    oversampling.val1 = 1;    /* Normal mode */
    oversampling.val2 = 0;

    /* Thiết lập các thuộc tính cảm biến gyro */
    sensor_attr_set(dev, SENSOR_CHAN_GYRO_XYZ,
                    SENSOR_ATTR_FULL_SCALE, &full_scale);

    sensor_attr_set(dev, SENSOR_CHAN_GYRO_XYZ,
                    SENSOR_ATTR_OVERSAMPLING, &oversampling);

    /* Set sampling frequency cuối cùng */
    sensor_attr_set(dev, SENSOR_CHAN_GYRO_XYZ,
                    SENSOR_ATTR_SAMPLING_FREQUENCY, &sampling_freq);

    /* Thông báo đã tìm thấy thiết bị */
    printk("Found device \"%s\", getting sensor data\n", dev->name);

    return dev;
}

#endif


int sensor_data_collector(void)
{
#ifdef CONFIG_SIMULATED_SENSOR
    const struct device *sim_dev = get_simulated_sensor();

    if (sim_dev == NULL) {
        return 0;
    }

    while (1) {
        sensorsreadings value;

        sensor_sample_fetch(sim_dev);

        // Simulated sensor
        sensor_channel_get(sim_dev, SENSOR_CHAN_AMBIENT_TEMP, &value.temp);
        sensor_channel_get(sim_dev, SENSOR_CHAN_PRESS, &value.press);
        sensor_channel_get(sim_dev, SENSOR_CHAN_HUMIDITY, &value.humidity);
        sensor_channel_get(sim_dev, SENSOR_CHAN_ACCEL_XYZ, value.acc);

        printk("Sensor Thread Reporting!\n");
        printk("AX: %d.%06d; AY: %d.%06d; AZ: %d.%06d\n",
               value.acc[0].val1, value.acc[0].val2,
               value.acc[1].val1, value.acc[1].val2,
               value.acc[2].val1, value.acc[2].val2);

        printk("T: %d.%06d; P: %d.%06d; H: %d.%06d\n",
               value.temp.val1, value.temp.val2,
               value.press.val1, value.press.val2,
               value.humidity.val1, value.humidity.val2);

        k_sleep(K_SECONDS(CONFIG_APP_CONTROL_SAMPLING_INTERVAL_S));
    }
#else
/* ================================================================
 *  Read and print data from BME688 (environmental) and BMI270 (motion)
 * ================================================================ */

const struct device *dev_bme688 = get_bme688_sensor();
const struct device *dev_bmi270 = get_bmi270_sensor();

/* Kiểm tra thiết bị đã khởi tạo thành công hay chưa */
if (dev_bme688 == NULL) {
    printk("Error: BME688 sensor not found!\n");
    return 0;
}

if (dev_bmi270 == NULL) {
    printk("Error: BMI270 sensor not found!\n");
    return 0;
}

/* Vòng lặp chính: đọc dữ liệu cảm biến liên tục */
while (1) {
    sensorsreadings value;

    /* Lấy mẫu dữ liệu mới từ hai cảm biến */
    sensor_sample_fetch(dev_bmi270);
    sensor_sample_fetch(dev_bme688);

    /* Đọc các kênh dữ liệu từ BME688 */
    sensor_channel_get(dev_bme688, SENSOR_CHAN_AMBIENT_TEMP, &value.temp);
    sensor_channel_get(dev_bme688, SENSOR_CHAN_PRESS, &value.press);
    sensor_channel_get(dev_bme688, SENSOR_CHAN_HUMIDITY, &value.humidity);
    sensor_channel_get(dev_bme688, SENSOR_CHAN_GAS_RES, &value.gas_res);

    /* Đọc các kênh dữ liệu từ BMI270 */
    sensor_channel_get(dev_bmi270, SENSOR_CHAN_ACCEL_XYZ, value.acc);
    sensor_channel_get(dev_bmi270, SENSOR_CHAN_GYRO_XYZ, value.gyr);

    /* In dữ liệu ra console */
    printk("\n================ Sensor Thread Reporting ================\n");

    /* Dữ liệu gia tốc và gyro */
    printk("AX: %d.%06d | AY: %d.%06d | AZ: %d.%06d | "
           "GX: %d.%06d | GY: %d.%06d | GZ: %d.%06d\n",
           value.acc[0].val1, value.acc[0].val2,
           value.acc[1].val1, value.acc[1].val2,
           value.acc[2].val1, value.acc[2].val2,
           value.gyr[0].val1, value.gyr[0].val2,
           value.gyr[1].val1, value.gyr[1].val2,
           value.gyr[2].val1, value.gyr[2].val2);

    /* Dữ liệu môi trường từ BME688 */
    printk("T: %d.%06d °C | P: %d.%06d kPa | H: %d.%06d %% | G: %d.%06d Ω\n",
           value.temp.val1, value.temp.val2,
           value.press.val1, value.press.val2,
           value.humidity.val1, value.humidity.val2,
           value.gas_res.val1, value.gas_res.val2);

    /* Delay giữa hai lần đọc (lấy từ cấu hình prj.conf) */
    k_sleep(K_SECONDS(CONFIG_APP_CONTROL_SAMPLING_INTERVAL_S));
}
#endif

    return 0;
}



K_THREAD_DEFINE (sensor_data_collector_id, SENSOR_THREAD_STACKSIZE, sensor_data_collector, NULL,

NULL, NULL, SENSOR_THREAD_PRIORITY, 0, 1000);