#include <windows.h>
#include <string.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct Data
{
    unsigned length, capacity;
    volatile LONG refs;
    char text[1];
};
struct StringData
{
    Data *data;
    void *FUN_0090F320(const char *, unsigned);
};
static struct
{
    int FUN_009ABC60(int, StringData *);
    // Creates a reference-counted string and passes it to the wrapped operation.
    // FUNCTION: 0x009ABCF0
    int FUN_009ABCF0(int arg, const char *str, unsigned len)
    {
        if (len == -1)
            len = strlen(str);
        StringData s;
        s.FUN_0090F320(str, len);
        int result = FUN_009ABC60(arg, &s);
        Data *data = s.data;
        if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0)
            GMemory::Free(data);
        return result;
    }
} object;
int use(int a, const char *s, unsigned n)
{
    return object.FUN_009ABCF0(a, s, n);
}
