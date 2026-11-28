#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>
#include "ECPrivate/MemoryManager.h"

// FUNCTION: 0x004B8B90
ECPrivate::Pool *ECPrivate::MemoryManager::FindPoolContaining(void *ptr)
{
    unsigned int i = 0;
    do
    {
        if (poolSlots[i] != 0)
        {
            if (poolSlots[i]->ContainsAddress(ptr))
            {
                return poolSlots[i];
            }
        }
        i = i + 1;
    } while (i < 4);
    return 0;
}

namespace ECPrivate
{
// FUNCTION: 0x004B8C60
void LogPrintf(const wchar_t *fmt, ...)
{
    static FILE *s_file;
    wchar_t buf[2048];
    if (fmt != 0)
    {
        va_list args;
        va_start(args, fmt);
        size_t count = _vswprintf(buf, fmt, args);
        if (s_file != 0 && count > 0)
        {
            fwrite(buf, 2, count, s_file);
            fflush(s_file);
            return;
        }
        OutputDebugStringW(buf);
    }
}

} // namespace ECPrivate

// FUNCTION: 0x004B9100
ECPrivate::Pool *ECPrivate::MemoryManager::FindPoolById(int id)
{
    unsigned int i = 0;
    while (poolSlots[i] == 0 || poolSlots[i]->id != id)
    {
        i = i + 1;
        if (i >= 4)
        {
            return 0;
        }
    }
    return poolSlots[i];
}

// FUNCTION: 0x004B9810
int ECPrivate::Pool::CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, void *name)
{
    return -1;
}

namespace ECPrivate
{
// FUNCTION: 0x004B9820
unsigned int __stdcall AlignedBlockSize(unsigned int size, unsigned int shift)
{
    __int64 mask = (int)((1 << shift) - 1);
    return ((unsigned int)mask + size + 0x10) & ~(unsigned int)mask;
}
} // namespace ECPrivate

// FUNCTION: 0x004BB600
bool ECPrivate::BlockPool::SetSubPoolGranule(unsigned int size)
{
    granule = size;
    return true;
}
