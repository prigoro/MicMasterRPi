#ifndef LOGING_H
#define LOGING_H

// #include <cstring>
#include "../main.h"

#include <cstdarg> // Для работы с va_list
#include <cstdio>  // Для printf



#ifdef __cplusplus
extern "C" {
#endif
using namespace std;

class Logs {
  private:
    void _INFO(const string & tag, const string & log, const string & val);

  public:
    Logs();

    void INFO(string tag, const char * format, ...);
    void FUNC(string tag, const char * format, ...);
    void WRN(string tag, const char * format, ...);
    void ERR(string tag, const char * format, ...);
    void DBG(string tag, const char * format, ...);
};

extern Logs LOG;

#ifdef __cplusplus
}
#endif

#endif // LOGING_H
