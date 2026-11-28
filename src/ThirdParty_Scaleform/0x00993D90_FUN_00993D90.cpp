struct GFxTextFormat;
struct RefOps
{
    void(__thiscall *AddRef)(GFxTextFormat *);
    void(__fastcall *Release)(GFxTextFormat *, int);
};
struct GFxTextFormat
{
    int unk0;
    unsigned unk4;
    RefOps *unk8;
    int pad[8];
    GFxTextFormat(const GFxTextFormat &) throw();
    ~GFxTextFormat() throw();
    RefOps *ops()
    {
        return *(RefOps **)((char *)this + 8);
    }
    GFxTextFormat *FUN_009A0EE0(GFxTextFormat *, int);
};
struct Owner_009898A0
{
    unsigned short *chars;
    char pad[24];
    unsigned FUN_00985120();
    int FUN_0098A030(int);
};
struct Entry
{
    GFxTextFormat *format;
    unsigned pos;
    unsigned short ch;
};
struct Iterator
{
    Entry *FUN_00987910();
};

struct FormatAllocator
{
    GFxTextFormat *FUN_0098B7D0(GFxTextFormat *);
};
struct Source
{
    char pad[24];
    FormatAllocator *allocator;
    Owner_009898A0 data;
    unsigned end;
    __forceinline unsigned GetSize()
    {
        return data.FUN_00985120();
    }
    __forceinline unsigned GetEnd()
    {
        return end;
    }
    __forceinline unsigned short GetChar(unsigned i)
    {
        return data.chars[i];
    }
    __forceinline int GetN(unsigned i)
    {
        return data.FUN_0098A030(i);
    }
};
struct State
{
    char pad[0x14d];
    unsigned char flags;
};
struct Position
{
    char pad[0x1c];
    unsigned pos;
};

struct ScaleformUnknown
{
    char pad[0x1c];
    Source *source;
    char pad20[8];
    unsigned index;
    State *state;
    Position *position;
    char pad34[0x18];
    Iterator iter;
    char pad50[0x1c];
    GFxTextFormat *format;
    unsigned offset;
    unsigned short ch;
    GFxTextFormat **FUN_00993D90();
};
// Retrieves the current character and its text format.
// FUNCTION: 0x00993D90
GFxTextFormat **ScaleformUnknown::FUN_00993D90()
{
    offset = iter.FUN_00987910()->pos;
    if (source && source->GetSize() > 0)
    {
        unsigned p = position->pos + offset;
        Source *src = source;
        if (p >= src->GetEnd())
        {
            if (p == src->GetEnd() && index < src->GetSize())
            {
                Entry *cur = iter.FUN_00987910();
                unsigned i = index;
                offset = cur->pos + i;
                ch = source->GetChar(i);
                int n = source->GetN(i);
                GFxTextFormat *f = iter.FUN_00987910()->format;
                FormatAllocator *alloc = source->allocator;
                int storage[11];
                GFxTextFormat *tmp = (GFxTextFormat *)storage;
                GFxTextFormat *result = alloc->FUN_0098B7D0(f->FUN_009A0EE0(tmp, n));
                if (format)
                    format->ops()->Release(format, 0);
                format = result;
                tmp->~GFxTextFormat();
                return &format;
            }
            Entry *e = iter.FUN_00987910();
            unsigned n = source->GetSize();
            offset = e->pos + n;
        }
    }
    Entry *e = iter.FUN_00987910();
    GFxTextFormat **out = &format;
    if (e->format)
        e->format->ops()->AddRef(e->format);
    if (*out)
        (*out)->ops()->Release(*out, 0);
    *out = e->format;
    if ((state->flags & 0x10) && iter.FUN_00987910()->ch)
        ch = '*';
    else
        ch = iter.FUN_00987910()->ch;
    return out;
}
