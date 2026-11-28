#include <new>
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
struct GASArrayObject
{
    GASArrayObject(int) throw();
};
struct GASArrayCtorFunction
{
    GASArrayObject *vfunction13(int value);
};
// FUNCTION: 0x009B8F80
GASArrayObject *GASArrayCtorFunction::vfunction13(int value)
{
    GASArrayObject *p = (GASArrayObject *)GMemory::Alloc(0x48);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASArrayObject(value);
    }
    return 0;
}
