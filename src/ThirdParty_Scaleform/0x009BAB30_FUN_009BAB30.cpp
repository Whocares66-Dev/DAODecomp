namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASColorObject
{
  public:
    GASColorObject(int value, int zero);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
class GASColorCtorFunction
{
  public:
    GASColorObject *vfunction13(int value);
};
// Allocates and constructs a color object.
// FUNCTION: 0x009BAB30
GASColorObject *GASColorCtorFunction::vfunction13(int value)
{
    void *p = GMemory::Alloc(0x38);
    if (p)
    {
        ((unsigned int *)p)[1] = 0x56471e89;
        ((unsigned int *)p)[2] = 0x9fe1234a;
        return new (p) GASColorObject(value, 0);
    }
    return 0;
}
