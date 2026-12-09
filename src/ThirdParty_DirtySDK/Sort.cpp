// TOOLCHAIN: rtm
#include "DirtySDK/Util.h"
#include "Fesl/FeslAlloc.h"
#include <stddef.h>
#include <stdarg.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include "DirtySDK/Net.h"

namespace DirtySDK
{

extern const int g_daysInMonthTable[2][12];
} // namespace DirtySDK

namespace DirtySDK
{

// FUNCTION: 0x0044F160
void MergeSort(void *context, char *base, int count, int size, int (*compare)(void *, const void *, const void *))
{
    int bufferLocal[256];
    int runsLocal[512];
    char *listLocal[2][512];
    int *runs;
    char **lists[2];
    void *buffer;
    if (count < 2)
        return;
    if (count < 512)
    {
        runs = runsLocal;
        lists[0] = listLocal[0];
        lists[1] = listLocal[1];
    }
    else
    {
        int bytes = count * 4;
        runs = (int *)FESL::Alloc(bytes, 'lsor', DirtyMemGroupQuery());
        lists[0] = (char **)FESL::Alloc(bytes, 'lsor', DirtyMemGroupQuery());
        lists[1] = (char **)FESL::Alloc(bytes, 'lsor', DirtyMemGroupQuery());
    }
    if (size <= 1024)
        buffer = bufferLocal;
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
        int *outRun = runs;
        int a = *r++;
        char **out = lists[~pass & 1];
        char **left = lists[pass & 1];
        char **leftEnd = left + a;
        char **right = leftEnd;
        int b = *r++;
        char **rightEnd = right + b;
        while (a)
        {
            while (left != leftEnd || right != rightEnd)
            {
                if (left == leftEnd)
                    *out++ = *right++;
                else if (right == rightEnd)
                    *out++ = *left++;
                else if (compare(context, *left, *right) <= 0)
                    *out++ = *left++;
                else
                    *out++ = *right++;
            }
            *outRun++ = a + b;
            a = *r++;
            b = *r++;
            left = rightEnd;
            leftEnd = left + a;
            right = leftEnd;
            rightEnd = right + b;
        }
        *outRun++ = 0;
        *outRun++ = 0;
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
    if (runs != runsLocal)
    {
        FESL::Free(runs, 'lsor', DirtyMemGroupQuery());
        FESL::Free(lists[0], 'lsor', DirtyMemGroupQuery());
        FESL::Free(lists[1], 'lsor', DirtyMemGroupQuery());
    }
    if (buffer != bufferLocal)
        FESL::Free(buffer, 'lsor', DirtyMemGroupQuery());
}
} // namespace DirtySDK
