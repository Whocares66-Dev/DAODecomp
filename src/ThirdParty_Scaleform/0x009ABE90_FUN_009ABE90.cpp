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
};
typedef struct
{
    Data *data;
    void FUN_0090F320(const char *, unsigned);
} StringTemp;
static struct
{
    void FUN_009ABDD0(int, StringTemp *);
    // Constructs a temporary string and passes it to the wrapped operation.
    // FUNCTION: 0x009ABE90
    void FUN_009ABE90(int a, const char *s, unsigned len)
    {
        unsigned n = len;
        if (n == (unsigned)-1)
            n = strlen(s);
        StringTemp *temp = (StringTemp *)&len;
        temp->FUN_0090F320(s, n);
        FUN_009ABDD0(a, temp);
        Data *p = temp->data;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
    }
} object;
void use(int a, const char *s, unsigned n)
{
    object.FUN_009ABE90(a, s, n);
}
