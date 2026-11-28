class GASPointObject
{
  public:
    GASPointObject(int arg);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASPointCtorFunction
{
  public:
    GASPointObject *vfunction13(int arg);
};
// FUNCTION: 0x009C7C60
GASPointObject *GASPointCtorFunction::vfunction13(int arg)
{
    GASPointObject *p = (GASPointObject *)GMemory::Alloc(0x30);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASPointObject(arg);
    }
    return 0;
}
