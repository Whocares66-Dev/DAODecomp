#include <new>
struct GASBooleanObject
{
    int pad0;
    int unk04;
    int unk08;
    GASBooleanObject(int arg) throw();
};
struct GASBooleanCtorFunction
{
    GASBooleanObject *vfunction13(int arg);
};
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
// FUNCTION: 0x009B9800
GASBooleanObject *GASBooleanCtorFunction::vfunction13(int arg)
{
    GASBooleanObject *p = (GASBooleanObject *)GMemory::Alloc(0x34);
    if (p != 0)
    {
        p->unk04 = 0x56471e89;
        p->unk08 = 0x9fe1234a;
        return new (p) GASBooleanObject(arg);
    }
    return 0;
}
