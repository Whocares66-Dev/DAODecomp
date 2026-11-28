class GASSoundObject
{
  public:
    GASSoundObject(int arg);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASSoundCtorFunction
{
  public:
    GASSoundObject *vfunction13(int arg);
};
// FUNCTION: 0x009B9AE0
GASSoundObject *GASSoundCtorFunction::vfunction13(int arg)
{
    GASSoundObject *p = (GASSoundObject *)GMemory::Alloc(0x38);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASSoundObject(arg);
    }
    return 0;
}
