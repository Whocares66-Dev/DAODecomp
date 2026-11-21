#include <stdarg.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace Multithreading {

}

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
    void WriteEntry(const wchar_t* file, int line, unsigned short level, wchar_t* msg, bool flag);
    int pad0[0x48 / 4];
    wchar_t lineBuffer[0x400];
    unsigned char channelEnabled[0x30];
    char pad1[0x880 - 0x878];
    Multithreading::Mutex* lock;
};

extern "C" int __cdecl __vsnwprintf(wchar_t* buffer, size_t count, const wchar_t* format, va_list argptr);

// FUNCTION: 0x004BF9A0
void ECLog::Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...)
{
    if (level <= 0x30 && log->channelEnabled[(short)level] != 0) {
        log->lock->Lock(-1);
        wchar_t* buf = log->lineBuffer;
        buf[0] = L'\0';
        if (fmt != 0) {
            va_list args;
            va_start(args, fmt);
            __vsnwprintf(buf, 0x400, fmt, args);
        }
        log->WriteEntry(file, line, level, buf, true);
        log->lock->Unlock();
    }
}
