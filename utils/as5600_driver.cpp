#include "as5600_driver.h"
#include <algorithm>

#ifdef __cplusplus
extern "C" {
#endif

#define LOG_TAG "as5600_driver.cpp"

void Encoder::_as5600_run()
{
    const std::string i2cDevice = "/dev/i2c-1";

    _as5600_file = open(i2cDevice.c_str(), O_RDWR);
    if(_as5600_file < 0) {
        std::cerr << "Failed to open I2C device." << std::endl;
        return;
    }

    if(ioctl(_as5600_file, I2C_SLAVE, AS5600_I2C_ADDR) < 0) {
        std::cerr << "Failed to connect to device with address 0x36." << std::endl;
        close(_as5600_file);
        return;
    }

    // Reading the current configuration register
    uint8_t buffer[2] = {CONF_REG}; // Send the address of the register to read
    if(write(_as5600_file, buffer, 1) != 1) {
        std::cerr << "Failed to send register address to read." << std::endl;
        close(_as5600_file);
        return;
    }

    uint8_t confData[2] = {0};
    if(read(_as5600_file, confData, 2) != 2) {
        std::cerr << "Не удалось прочитать данные из конфигурационного регистра." << std::endl;
        close(_as5600_file);
        return;
    }

    // Changing bits 3:2 in the low byte
    confData[1] &= ~(0b11 << 2);                    // Clearing 3:2 bits
    confData[1] |= ((HYSTERESIS_MODE & 0b11) << 2); // Set new values ​​from HYSTERESIS_MODE

    // Write the changed value back
    buffer[0] = CONF_REG;    // Register address
    buffer[1] = confData[0]; // High byte
    buffer[2] = confData[1]; // Low byte
    if(write(_as5600_file, buffer, 3) != 3) {
        std::cerr << "Failed to write data to configuration register." << std::endl;
        close(_as5600_file);
        return;
    }
}

float Encoder::_readAngle(int file)
{
    uint8_t buf[2];

    // Читаем MSB (0x0E)
    buf[0] = ANGLE_MSB_REG;
    if(write(file, buf, 1) != 1) {
        LOG.ERR(LOG_TAG, "Ошибка записи в регистр MSB.");
        return -1;
    }
    if(read(file, buf, 1) != 1) {
        LOG.ERR(LOG_TAG, "Ошибка чтения регистра MSB.");
        return -1;
    }
    uint8_t msb = buf[0];

    // Читаем LSB (0x0F)
    buf[0] = ANGLE_LSB_REG;
    if(write(file, buf, 1) != 1) {
        LOG.ERR(LOG_TAG, "Ошибка записи в регистр LSB.");
        return -1;
    }
    if(read(file, buf, 1) != 1) {
        LOG.ERR(LOG_TAG, "Ошибка чтения регистра LSB.");
        return -1;
    }
    uint8_t lsb = buf[0];

    // Составляем 12-битное значение
    uint16_t angle_raw = ((msb << 8) | lsb) & 0x0FFF;

    // Преобразуем в градусы
    float angle_degrees = (angle_raw / 4096.0) * 360.0;

    return std::round(angle_degrees);
}

float Encoder::_read_median_angle(int file)
{
    static float angle_buffer[MEDIAN_WINDOW] = {0};
    static int index                         = 0;

    // Считываем новый угол
    float new_angle = _readAngle(file);
    if(new_angle < 0) return -1; // Проверка на ошибку

    // Добавляем значение в буфер
    angle_buffer[index] = new_angle;
    index               = (index + 1) % MEDIAN_WINDOW;

    // Копируем и сортируем буфер для медианы
    float sorted_buffer[MEDIAN_WINDOW];
    std::copy(std::begin(angle_buffer), std::end(angle_buffer), std::begin(sorted_buffer));
    std::sort(std::begin(sorted_buffer), std::end(sorted_buffer));

    return sorted_buffer[MEDIAN_WINDOW / 2];
}

Encoder::Encoder()
{}

Encoder::~Encoder()
{
    stop(); // Останавливаем поток, если он работает
    std::cout << "[INFO] Encoder object destroyed and thread stopped." << std::endl;
}

void Encoder::run(std::function<void(int, int)> callback)
{
    std::lock_guard<std::mutex> lock(thread_mutex); // Синхронизация доступа

    // Останавливаем предыдущий поток, если он работает
    if(as5600_thread.joinable()) {
        stop_thread = true;   // Устанавливаем флаг завершения
        as5600_thread.join(); // Ждём завершения потока
        stop_thread = false;  // Сбрасываем флаг
    }

    // Запускаем новый поток
    as5600_thread = std::thread([this, callback]() {
        std::cout << "[INFO] Starting AS5600 thread." << std::endl;

        _as5600_run();

        float old_angle = _readAngle(_as5600_file);
        if(old_angle < 0) {
            std::cerr << "Ошибка чтения угла при запуске." << std::endl;
            close(_as5600_file);
            return;
        }

        while(!stop_thread) {
            float angle = _readAngle(_as5600_file);
            if(angle >= 0 && angle != old_angle) {
                int new_angle = static_cast<int>(angle);
                int old       = static_cast<int>(old_angle);
                int diff      = new_angle - old;

                // Обработка перехода через 0/360
                if(diff > 180) {
                    diff -= 360; // Пример: 10 - 350 = -340 → корректно -20
                } else if(diff < -180) {
                    diff += 360; // Пример: 350 - 10 = 340 → корректно +20
                }

                callback(new_angle, diff);
                old_angle = angle;
            }
            usleep(50000);
        }

        close(_as5600_file);
        std::cout << "[INFO] AS5600 thread stopped." << std::endl;
    });
}

void Encoder::stop()
{
    if(as5600_thread.joinable()) {
        std::cout << "Encoder::stop" << std::endl;
        stop_thread = true;   // Устанавливаем флаг завершения
        as5600_thread.join(); // Ждём завершения потока
        stop_thread = false;  // Сбрасываем флаг
    }
}

Encoder encoder;

#ifdef __cplusplus
}
#endif