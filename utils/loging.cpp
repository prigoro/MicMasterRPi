#include "loging.h"

// #define LOG_INFO_TXT "[INFO]   "
// #define LOG_INFO_CLR "32" // 32 - green, 31 - red, 33 - yellow, 34 - blue, 37 - white

// #define LOG_FUNC_TXT "[FUNC]   "
// #define LOG_FUNC_CLR "34" // 32 - green, 31 - red, 33 - yellow, 34 - blue, 37 - white

// #define LOG_WRN_TXT "[WARNING]"
// #define LOG_WRN_CLR "33" // 32 - green, 31 - red, 33 - yellow, 34 - blue, 37 - white

// #define LOG_ERR_TXT "[ERROR]  "
// #define LOG_ERR_CLR "31" // 32 - green, 31 - red, 33 - yellow, 34 - blue, 37 - white

// #define LOG_DBG_TXT "[DEBUG]  "
// #define LOG_DBG_CLR "37" // 32 - green, 31 - red, 33 - yellow, 34 - blue, 37 - white

// #define LOG_USE_Color 1
// #define LOG_USE_BOLD_FNT 1
// #define LOG_SHOW_TIME 0
// #define LOG_SHOW_KIND 1
// #define LOG_SHOW_TAG 1

// #define LOG_SHOW_INFO_LOGS 1
// #define LOG_SHOW_FUNC_LOGS 1
// #define LOG_SHOW_WARNING_LOGS 1
// #define LOG_SHOW_ERRORS_LOGS 1
// #define LOG_SHOW_DEBUG_LOGS 1

#ifdef __cplusplus
extern "C" {
#endif

Logs::Logs()
{}

// --------------- INFO -----------------
void Logs::INFO(string tag, const char * format, ...)
{

    static std::mutex logMutex;
    std::lock_guard<std::mutex> lock(logMutex);

#if LOG_SHOW_INFO_LOGS == 1
    // cout << "\n" << ends;

    // Цвет
#if LOG_USE_Color == 1
    const std::string color = "\033[" + std::string(LOG_INFO_CLR) + "m";
    std::cout << color;
#endif

    // Время
#if LOG_SHOW_TIME == 1
    auto now       = std::time(nullptr);
    auto localTime = *std::localtime(&now);
    std::cout << "[" << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << "] ";
#endif

    // Тип лога
#if LOG_SHOW_KIND == 1
    std::cout << LOG_INFO_TXT << " ";
#endif

    // Тэг
#if LOG_SHOW_TAG == 1
    std::cout << "[" << tag << "] ";
#endif

    // Форматированное сообщение
    va_list args;
    va_start(args, format);

    char buffer[1024];
    std::vsnprintf(buffer, sizeof(buffer), format, args);
    std::cout << buffer;

    va_end(args);

#if LOG_USE_Color == 1
    std::cout << "\033[0m"; // Сброс цвета
#endif

    std::cout << std::endl; // Сброс потока
#endif
}

// --------------- FUNC -----------------
void Logs::FUNC(string tag, const char * format, ...)
{
    static std::mutex logMutex;
    std::lock_guard<std::mutex> lock(logMutex);

#if LOG_SHOW_FUNC_LOGS == 1
    // cout << "\n" << ends;

    // Цвет
#if LOG_USE_Color == 1
    const std::string color = "\033[" + std::string(LOG_FUNC_CLR) + "m";
    std::cout << color;
#endif

    // Время
#if LOG_SHOW_TIME == 1
    auto now       = std::time(nullptr);
    auto localTime = *std::localtime(&now);
    std::cout << "[" << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << "] ";
#endif

    // Тип лога
#if LOG_SHOW_KIND == 1
    std::cout << LOG_FUNC_TXT << " ";
#endif

    // Тэг
#if LOG_SHOW_TAG == 1
    std::cout << "[" << tag << "] ";
#endif

    // Форматированное сообщение
    va_list args;
    va_start(args, format);

    char buffer[1024];
    std::vsnprintf(buffer, sizeof(buffer), format, args);
    std::cout << buffer;

    va_end(args);

    // Сброс цвета
#if LOG_USE_Color == 1
    std::cout << "\033[0m";
#endif

    // Завершение строки
    std::cout << std::endl;
#endif
}

// --------------- WARNING -----------------
void Logs::WRN(string tag, const char * format, ...)
{
static std::mutex logMutex;
    std::lock_guard<std::mutex> lock(logMutex);

#if LOG_SHOW_WARNING_LOGS == 1
    // Цвет
#if LOG_USE_Color == 1
    const std::string color = "\033[" + std::string(LOG_WRN_CLR) + "m";
    std::cout << color;
#endif

    // Время
#if LOG_SHOW_TIME == 1
    auto now = std::time(nullptr);
    auto localTime = *std::localtime(&now);
    std::cout << "[" << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << "] ";
#endif

    // Тип лога
#if LOG_SHOW_KIND == 1
    std::cout << LOG_WRN_TXT << " ";
#endif

    // Тэг
#if LOG_SHOW_TAG == 1
    std::cout << "[" << tag << "] ";
#endif

    // Форматированное сообщение
    va_list args;
    va_start(args, format);

    char buffer[1024];
    std::vsnprintf(buffer, sizeof(buffer), format, args);
    std::cout << buffer;

    va_end(args);

    // Сброс цветов
#if LOG_USE_Color == 1
    std::cout << "\033[0m";
#endif

    // Завершение строки
    std::cout << std::endl;
#endif
}

// --------------- ERROR -----------------
void Logs::ERR(string tag, const char * format, ...)
{
 static std::mutex logMutex;
    std::lock_guard<std::mutex> lock(logMutex);

#if LOG_SHOW_ERRORS_LOGS == 1
    // Цвет для ошибки
#if LOG_USE_Color == 1
    const std::string color = "\033[" + std::string(LOG_ERR_CLR) + "m";
    std::cout << color;
#endif

    // Время
#if LOG_SHOW_TIME == 1
    auto now = std::time(nullptr);
    auto localTime = *std::localtime(&now);
    std::cout << "[" << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << "] ";
#endif

    // Тип лога
#if LOG_SHOW_KIND == 1
    std::cout << LOG_ERR_TXT << " ";
#endif

    // Тэг
#if LOG_SHOW_TAG == 1
    std::cout << "[" << tag << "] ";
#endif

    // Форматированное сообщение
    va_list args;
    va_start(args, format);

    char buffer[1024];
    std::vsnprintf(buffer, sizeof(buffer), format, args);
    std::cout << buffer;

    va_end(args);

    // Сброс цветов
#if LOG_USE_Color == 1
    std::cout << "\033[0m";
#endif

    // Завершение строки
    std::cout << std::endl;
#endif
}

// --------------- DEBUG -----------------
void Logs::DBG(string tag, const char * format, ...)
{
    static std::mutex logMutex;
    std::lock_guard<std::mutex> lock(logMutex);

#if LOG_SHOW_DEBUG_LOGS == 1
    // Цвет
#if LOG_USE_Color == 1
    const std::string color = "\033[" + std::string(LOG_DBG_CLR) + "m";
    std::cout << color;
#endif

    // Время
#if LOG_SHOW_TIME == 1
    auto now       = std::time(nullptr);
    auto localTime = *std::localtime(&now);
    std::cout << "[" << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << "] ";
#endif

    // Тип лога
#if LOG_SHOW_KIND == 1
    std::cout << LOG_DBG_TXT << " ";
#endif

    // Тэг
#if LOG_SHOW_TAG == 1
    std::cout << "[" << tag << "] ";
#endif

    // Форматированное сообщение
    va_list args;
    va_start(args, format);

    char buffer[1024];
    std::vsnprintf(buffer, sizeof(buffer), format, args);
    std::cout << buffer;

    va_end(args);

    // Сброс цветов
#if LOG_USE_Color == 1
    std::cout << "\033[0m";
#endif

    // Завершение строки
    std::cout << std::endl;
#endif
}

Logs LOG;

#ifdef __cplusplus
}
#endif
