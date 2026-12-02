// TOOLCHAIN: rtm
#include "DirtySDK/Util.h"
#include "Fesl/FeslAlloc.h"
#include <stddef.h>
#include <stdarg.h>
#include <ctype.h>
#include <string.h>
#include <intrin.h>
#include <time.h>

namespace DirtySDK
{
extern char DAT_00AE5EE5[];

int __cdecl FUN_008E5E6E(char *buffer, size_t count, const char *format, va_list args);

extern int DAT_00ae6858[2][12];
} // namespace DirtySDK

namespace DirtySDK
{
int DirtyMemGroupQuery();

// FUNCTION: 0x0044F160
void MergeSort(void *context, char *base, int count, int size, int (*compare)(void *, const void *, const void *))
{
    struct
    {
        int bufferLocal[256];
        int runsLocal[512];
        char *listLocal1[512];
        char *listLocal2[512];
    } storage;
    int *runs;
    char **lists[2];
    void *buffer;
    if (count < 2)
        return;
    if (count < 512)
    {
        runs = storage.runsLocal;
        lists[0] = storage.listLocal1;
        lists[1] = storage.listLocal2;
    }
    else
    {
        int bytes = count * 4;
        runs = (int *)FESL::Alloc(bytes, 'lsor', DirtyMemGroupQuery());
        lists[0] = (char **)FESL::Alloc(bytes, 'lsor', DirtyMemGroupQuery());
        lists[1] = (char **)FESL::Alloc(bytes, 'lsor', DirtyMemGroupQuery());
    }
    if (size <= 1024)
        buffer = storage.bufferLocal;
    else
        buffer = FESL::Alloc(size, 'lsor', DirtyMemGroupQuery());
    char *cur = (char *)base;
    char *end = cur + count * size;
    char **p = lists[0];
    *p = cur;
    cur += size;
    int *run = runs;
    *run = 1;
    while (cur != end)
    {
        if (compare(context, *p, cur) <= 0)
            ++*run;
        else
            *++run = 1;
        *++p = cur;
        cur += size;
    }
    *++run = 0;
    run[1] = 0;
    unsigned pass = 0;
    while (runs[1])
    {
        int *r = runs;
        struct
        {
            int *outRun;
            char **leftEnd;
        } merge;
        merge.outRun = runs;
        int a = *r++;
        char **out = lists[~pass & 1];
        char **left = lists[pass & 1];
        merge.leftEnd = left + a;
        char **right = merge.leftEnd;
        int b = *r++;
        char **rightEnd = right + b;
        while (a)
        {
            while (left != merge.leftEnd || right != rightEnd)
            {
                if (left == merge.leftEnd)
                    *out++ = *right++;
                else if (right == rightEnd)
                    *out++ = *left++;
                else if (compare(context, *left, *right) <= 0)
                    *out++ = *left++;
                else
                    *out++ = *right++;
            }
            *merge.outRun++ = a + b;
            a = *r++;
            b = *r++;
            left = rightEnd;
            merge.leftEnd = left + a;
            right = merge.leftEnd;
            rightEnd = right + b;
        }
        *merge.outRun++ = 0;
        *merge.outRun++ = 0;
        ++pass;
    }
    if (pass)
    {
        char **order = lists[pass & 1];
        for (int i = 0; i < count; ++i)
        {
            if (order[i])
            {
                memcpy(buffer, order[i], size);
                int j = i;
                int next = (order[j] - base) / size;
                while (next != i)
                {
                    memcpy(order[j], order[next], size);
                    order[j] = 0;
                    j = next;
                    next = (order[j] - base) / size;
                }
                memcpy(order[j], buffer, size);
                order[j] = 0;
            }
        }
    }
    if (runs != storage.runsLocal)
    {
        FESL::Free(runs, 'lsor', DirtyMemGroupQuery());
        FESL::Free(lists[0], 'lsor', DirtyMemGroupQuery());
        FESL::Free(lists[1], 'lsor', DirtyMemGroupQuery());
    }
    if (buffer != storage.bufferLocal)
        FESL::Free(buffer, 'lsor', DirtyMemGroupQuery());
}
} // namespace DirtySDK
