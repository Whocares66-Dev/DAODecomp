__forceinline void *operator new(unsigned int, void *p) throw()
{
    return p;
}
class GFxTextFormat;
class GFxTextAllocator
{
  public:
    GFxTextFormat *FUN_0098D5D0(int a, int b);
    void FUN_0098CBB0(GFxTextFormat *value, int a, int b);
};
class GFxTextFormat
{
  public:
    int pad0;
    unsigned field_0x4;
    unsigned field_0x8;
    int pad1[8];
    GFxTextFormat(GFxTextAllocator *allocator) throw();
};
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
GFxTextAllocator *__fastcall FUN_00989E90(void *object);
// Forwards format arguments to the allocator after allocating a format.
// FUNCTION: 0x0098D5D0
GFxTextFormat *GFxTextAllocator::FUN_0098D5D0(int a, int b)
{
    GFxTextFormat *p = (GFxTextFormat *)GMemory::Alloc(0x2c);
    if (p)
    {
        p->field_0x4 = 0x56471e89;
        p->field_0x8 = 0x9fe1234a;
        __assume(p != 0);
        p = new (p) GFxTextFormat(FUN_00989E90(this));
    }
    else
    {
        p = 0;
    }
    FUN_0098CBB0(p, a, b);
    return p;
}
