class GASMatrixObject
{
  public:
    GASMatrixObject(int arg);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASMatrixCtorFunction
{
  public:
    GASMatrixObject *vfunction13(int arg);
};
// FUNCTION: 0x009C6500
GASMatrixObject *GASMatrixCtorFunction::vfunction13(int arg)
{
    GASMatrixObject *p = (GASMatrixObject *)GMemory::Alloc(0x30);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASMatrixObject(arg);
    }
    return 0;
}
