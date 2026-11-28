class GASNumberObject
{
  public:
    GASNumberObject(int arg);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASNumberCtorFunction
{
  public:
    GASNumberObject *vfunction13(int arg);
};
// Allocates and initializes a GASNumberObject for the constructor function.
// FUNCTION: 0x009B3810
GASNumberObject *GASNumberCtorFunction::vfunction13(int arg)
{
    GASNumberObject *p = (GASNumberObject *)GMemory::Alloc(0x40);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASNumberObject(arg);
    }
    return 0;
}
