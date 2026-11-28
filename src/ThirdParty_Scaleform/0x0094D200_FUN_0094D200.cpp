namespace GMemory
{
void __stdcall Free(void *);
}
void __cdecl FUN_0094D0E0(void *);
struct ArrayA
{
    void *data;
    int a, b;
    void FUN_009478A0(int);
    ~ArrayA() throw()
    {
        FUN_009478A0(0);
        if (data)
            GMemory::Free(data);
    }
};
struct ArrayB
{
    void *data;
    int a, b;
    void FUN_00947970(int);
    ~ArrayB() throw()
    {
        FUN_00947970(0);
        if (data)
            GMemory::Free(data);
    }
};
struct Item
{
    char pad[0xc];
    void FUN_00944880();
    ~Item() throw()
    {
        FUN_00944880();
    }
};
class GFxShapeBase
{
  public:
    virtual ~GFxShapeBase() throw();
    char pad[0x2c];
};
class GFxShapeWithStyles : public GFxShapeBase
{
  public:
    Item a;
    char pad3C[0x10];
    int unk4C;
    Item b;
    ArrayA c;
    ArrayB d;
    virtual ~GFxShapeWithStyles() throw();
};
// Destroys the shape's style arrays and base resources.
// FUNCTION: 0x0094D200
GFxShapeWithStyles::~GFxShapeWithStyles() throw()
{
    FUN_0094D0E0(&unk4C);
}
