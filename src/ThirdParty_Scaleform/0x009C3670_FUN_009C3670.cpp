class GASDate
{
  public:
    GASDate(int arg);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASDateCtorFunction
{
  public:
    GASDate *vfunction13(int arg);
};
// FUNCTION: 0x009C3670
GASDate *GASDateCtorFunction::vfunction13(int arg)
{
    GASDate *p = (GASDate *)GMemory::Alloc(0x60);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASDate(arg);
    }
    return 0;
}
