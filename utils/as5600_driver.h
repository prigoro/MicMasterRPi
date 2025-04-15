#ifndef AS5600_DRIVER_H
#define AS5600_DRIVER_H

#include "../main.h"

#ifdef __cplusplus
extern "C" {
#endif

// void as5600_run();
void AS5600_stop_th();
void AS5600_th(std::function<void(int, int)> callback);

// Пользовательская функция (колбэк)
// auto callback1 = [](int angle, int iterator) {
//     std::cout << "CB1 Угол: " << angle << " градусов. Направление: " << (direction ? "+" : "-") << std::endl;
// };

class Encoder {
  private:
    int _as5600_file;

    std::atomic<bool> stop_thread{false}; // Флаг для остановки потока
    std::mutex thread_mutex;              // Мьютекс для управления запуском потоков
    std::thread as5600_thread;            // Объект потока

    void _as5600_run();
    float _readAngle(int file);
    float _read_median_angle(int file);

  public:
    Encoder();
    ~Encoder();
    void run(std::function<void(int, int)> callback);
    void stop();
};

extern Encoder encoder;

#ifdef __cplusplus
}
#endif

#endif /*AS5600_DRIVER_H*/