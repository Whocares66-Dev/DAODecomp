class GASMovieClipLoader
{
  public:
    GASMovieClipLoader(int arg);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASMovieClipLoaderCtorFunction
{
  public:
    GASMovieClipLoader *vfunction13(int arg);
};
// From src/ThirdParty_Scaleform/0x009BBFD0_FUN_009BBFD0.cpp
// FUNCTION: 0x009BBFD0
GASMovieClipLoader *GASMovieClipLoaderCtorFunction::vfunction13(int arg)
{
    GASMovieClipLoader *p = (GASMovieClipLoader *)GMemory::Alloc(0x34);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASMovieClipLoader(arg);
    }
    return 0;
}

struct State
{
    unsigned char flags;
    int unk4;
    void FUN_009CEB90(unsigned char);
};
struct Entry
{
    int data[10];
    void FUN_009CEDB0(State *);
};
struct Vector
{
    Entry *data;
    unsigned count;
    void FUN_009478A0(unsigned);
};
struct Buffer
{
    int pad[23];
    Vector entries;
};
struct Owner
{
    int pad[4];
    Buffer *buffer;
    unsigned field14;
    int field18;
    int pad1c[12];
    State state;
};
// Adds the current state to the buffer and returns the new entry.
// From src/ThirdParty_Scaleform/0x009DBA80_FUN_009DBA80.cpp
// FUNCTION: 0x009DBA80
Entry *__fastcall FUN_009DBA80(Owner *self)
{
    State *state = &self->state;
    state->FUN_009CEB90(0);
    Buffer *b = self->buffer;
    self->state.unk4 = 0;
    Vector *v = &b->entries;
    unsigned n = v->count + 1;
    v->FUN_009478A0(n);
    v->data[n - 1].FUN_009CEDB0(state);
    self->field14 = b->entries.count;
    self->field18 = 0;
    return &self->buffer->entries.data[self->buffer->entries.count - 1];
}
