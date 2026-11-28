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
// From src/ThirdParty_Scaleform/0x009C3670_FUN_009C3670.cpp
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

struct RefState
{
    unsigned char flags;
    void FUN_009CEB90(unsigned char flags);
};
struct Entry
{
    int pad[10];
    void FUN_009CEDB0(RefState *source);
};
struct Buffer
{
    Entry *data;
    int size;
    void FUN_009478A0(int size);
};
struct Parent
{
    int pad[23];
    Buffer buffer;
};
struct GFxDrawingContext
{
    int pad0[4];
    Parent *parent;
    int unk14;
    int unk18;
    int pad1[12];
    RefState ref;
    int unk50;
    void SetFill(unsigned int color);
};
// Maintains a state object's backing buffer and initializes the next entry.
// From src/ThirdParty_Scaleform/0x009DBB50_FUN_009DBB50.cpp
// FUNCTION: 0x009DBB50
void GFxDrawingContext::SetFill(unsigned int color)
{
    RefState *ref = (RefState *)((char *)this + 0x4C);
    ref->FUN_009CEB90(0);
    this->unk50 = (int)color;
    Parent *param = this->parent;
    Buffer *buffer = &param->buffer;
    int size = buffer->size + 1;
    buffer->FUN_009478A0(size);
    buffer->data[size - 1].FUN_009CEDB0(ref);
    this->unk14 = param->buffer.size;
    this->unk18 = 0;
}
