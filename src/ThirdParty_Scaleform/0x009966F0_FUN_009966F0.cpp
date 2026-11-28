#include <intrin.h>
struct Entry
{
    unsigned flags;
    int unk04;
    int unk08;
    int x;
    int unk10;
    union {
        int width;
        unsigned short smallWidth;
    };
};
struct Result;
struct Data
{
    Entry **entries;
    unsigned count;
    int pad[3];
    unsigned index;
    void FUN_009B0180(Result *, float);
};
struct Result
{
    Data *data;
    int unk04;
    unsigned index;
    int pad0C[2];
};
struct Glyph
{
    unsigned short unk00, advance, flags;
    unsigned short more;
};
struct Holder;
struct Resource
{
    void *unk00;
    void(__fastcall *release)(Holder *, int);
};
struct Holder
{
    int a, b;
    Resource *resource;
};
void __fastcall FUN_00924950(int *);
struct FUN_00973DE0_Type
{
    Glyph *first, *last;
    int pad08[17];
    int *ptr;
    Holder *holder;
    int tail[2];
    void FUN_009725B0();
    __forceinline bool IsFinished() const
    {
        return !first || first >= last;
    }
};
struct FUN_009745D0_Type
{
    unsigned flags;
    int unk04;
    int start;
    int x;
    int unk10;
    union {
        int width;
        unsigned short smallWidth;
    };
    FUN_00973DE0_Type *FUN_009745D0(FUN_00973DE0_Type *);
};
unsigned __fastcall FUN_009AF500(Data *);
struct ScaleformObject
{
    char pad00[0x2c];
    Data data;
    char pad44[0xb4];
    float offsetX, offsetY;
    bool ProcessFlags();
    int FUN_009966F0(float, float);
};
// Finds the character index at the supplied position.
// FUNCTION: 0x009966F0
int ScaleformObject::FUN_009966F0(float x, float y)
{
    ProcessFlags();
    Data *d = &data;
    x -= (*(float *)((char *)d + 0x18) - *(float *)((char *)d + 0xcc));
    y -= (*(float *)((char *)d + 0x1c) - *(float *)((char *)d + 0xd0));
    unsigned height = FUN_009AF500(d);
    Result result;
    d->FUN_009B0180(&result, (float)height + y);
    if (result.data && result.index < result.data->count && (int)result.index >= 0)
    {
        FUN_009745D0_Type *line = (FUN_009745D0_Type *)result.data->entries[result.index];
        float start = (float)line->x;
        unsigned char small = (unsigned char)((unsigned char)(line->flags >> 31) & 1);
        _ReadWriteBarrier();
        if (x >= start)
        {
            int width = small ? line->smallWidth : line->width;
            if (x <= (float)width + start)
            {
                float pos = x - start;
                int advance = 0;
                FUN_00973DE0_Type iterator;
                line->FUN_009745D0(&iterator);
                int index = 0;
                for (;;)
                {
                    _ReadWriteBarrier();
                    if (iterator.IsFinished())
                        break;
                    Glyph *glyph = iterator.first;
                    int amount = ((unsigned char)(glyph->more >> 6) & 1) ? -(int)glyph->advance : (int)glyph->advance;
                    advance += amount;
                    if ((float)advance > pos)
                        break;
                    index += glyph->flags >> 12;
                    iterator.FUN_009725B0();
                }
                unsigned base = line->start;
                if (((unsigned char)(line->flags >> 31) & 1) && (base &= 0xffffff) == 0xffffff)
                    base = -1;
                int answer = base + index;
                if (iterator.holder)
                    iterator.holder->resource->release(iterator.holder, 0);
                if (iterator.ptr)
                    FUN_00924950(iterator.ptr);
                return answer;
            }
        }
    }
    return -1;
}
