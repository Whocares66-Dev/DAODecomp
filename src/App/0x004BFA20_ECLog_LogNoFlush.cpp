#include <stdarg.h>
#include <stddef.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace Multithreading {

}

extern "C" int __vsnwprintf(wchar_t* buffer, size_t count, const wchar_t* format, va_list argptr);

class ECLog {
public:
    static void LogNoFlush(void* log, const wchar_t* file, int line, int level, const wchar_t* fmt, ...);
    void WriteEntry(const wchar_t* file, int line, int level, wchar_t* buf, bool flush);
    char pad0[0x48];
    wchar_t lineBuffer[0x400];
    unsigned char channelEnabled[0x30];
    char pad1[0x880 - 0x878];
    Multithreading::Mutex* lock;
};

// FUNCTION: 0x004BFA20
void ECLog::LogNoFlush(void* log, const wchar_t* file, int line, int level, const wchar_t* fmt, ...)
{
    ECLog* self = (ECLog*)log;
    unsigned short ch = (unsigned short)level;
    if (ch <= 0x30 && self->channelEnabled[(short)ch] != 0) {
        self->lock->Lock(-1);
        wchar_t* buf = self->lineBuffer;
        *buf = L'\0';
        if (fmt != 0) {
            va_list args;
            va_start(args, fmt);
            __vsnwprintf(buf, 0x400, fmt, args);
        }
        self->WriteEntry(file, line, level, buf, false);
        self->lock->Unlock();
    }
}
