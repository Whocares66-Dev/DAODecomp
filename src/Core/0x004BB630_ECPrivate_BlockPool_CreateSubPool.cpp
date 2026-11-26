#include <stdarg.h>
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"

typedef struct localeinfo_struct* _locale_t;
extern "C" int __cdecl _vswprintf_c_l(wchar_t* buffer, size_t count, const wchar_t* format, _locale_t locale, va_list args);

static int swprintf(wchar_t* buffer, size_t count, const wchar_t* format, ...)
{
    va_list args;
    int ret;
    va_start(args, format);
    ret = _vswprintf_c_l(buffer, count, format, 0, args);
    va_end(args);
    return ret;
}

// FUNCTION: 0x004BB630
int ECPrivate::BlockPool::CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, void* name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int g = granule;
    unsigned int total = g + size - 1;
    total = total - total % g;
    void* mem = Pool::Allocate(total, tagB, tagA, -1);
    if (mem != 0) {
        for (int i = 0; i < subPoolCount; ++i) {
            if (subPools[i].arena == 0) {
                unsigned int subId = ((unsigned int)i << 16) | id;
                wchar_t buf[128];
                if (name == 0) {
                    swprintf(buf, 128, L"SubPool %d", i);
                } else {
                    swprintf(buf, 128, L"SubPool %ls (%d)", name, i);
                }
                if (subPools[i].Initialize(subId, buf, mem, total, 4, 1)) {
                    return subId;
                }
            }
        }
    }
    return -1;
}
