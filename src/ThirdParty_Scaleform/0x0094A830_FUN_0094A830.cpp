#include <new>
#include "GFxMeshSet.h" // verified class header (tools/adopt.py)
// GMemory::Alloc, whose declaration is absent from GFxMeshSet.h.
void *__stdcall FUN_00419220(unsigned);
struct Object;
void __fastcall FUN_009D0B40(GFxMeshSet *, void *, float *, float);
void __fastcall FUN_009D3B10(GFxMeshSet *, void *, Object *, void *, int, int, int);
struct Storage
{
    int data;
    int *FUN_00946E50(int);
};
struct Source
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void *v10(int *);
    float unk4[4];
    int unk14;
    int unk18;
    Storage unk1c;
    int pad20[3];
    unsigned char flags;
    void FUN_0094A830(float, struct Input *, float);
};
struct Input
{
    char pad[0x18];
    float unk18;
    unsigned char unk1c;
    char pad1d[7];
    unsigned unk24;
};
struct GFx_PackedReader
{
    Source *source;
    unsigned char *data;
    unsigned a, b, c, d, pos, end;
    float scale;
    GFx_PackedReader(Source *);
    void FUN_00945E70();
    void FUN_00946CF0();
    void FUN_0094A320(Object *);
};
struct FUN_009D0C90
{
    int data[5];
    void Dispose();
};
struct ScaleformValue
{
    int data[2];
    void FUN_009D5810(float);
};
struct Object
{
    ScaleformValue value;
    FUN_009D0C90 a, b;
    int rest[7];
    void FUN_009D59B0(float);
    void FUN_009D5830();
};
Object *__fastcall FUN_00947160(Object *);
// Builds and caches a mesh from the packed shape data.
// FUNCTION: 0x0094A830
void Source::FUN_0094A830(float scale, Input *input, float margin)
{
    bool b;
    unsigned key;
    struct
    {
        float tolerance;
        int result;
        float temp;
    } locals;
    if ((input->unk1c & 0x10) && (input->unk24 & 0x100) && (((unsigned char)(input->unk24 >> 9) & 1) || !(flags & 1)))
    {
        b = true;
        locals.temp = (float)(scale * 0.8410000205039978);
        locals.temp = locals.temp * locals.temp;
        key = (*(unsigned *)&locals.temp >> 23) & 255;
    }
    else
    {
        b = false;
        locals.temp = scale;
        key = (*(unsigned *)&locals.temp >> 24) & 127;
    }
    locals.temp = (float)(20.0 / scale);
    unk14 = key;
    locals.tolerance = (float)(locals.temp * 0.75 * input->unk18);
    GFxMeshSet *mesh = (GFxMeshSet *)FUN_00419220(sizeof(GFxMeshSet));
    if (mesh)
        mesh = ::new (mesh) GFxMeshSet(locals.temp, locals.tolerance, !b, 0);
    else
        mesh = 0;
    Object object;
    FUN_00947160(&object);
    object.value.FUN_009D5810(locals.tolerance);
    *((unsigned char *)&object + 0x4c) = (flags >> 3) & 1;
    if (flags & 0x10)
        ((void(__thiscall *)(GFxMeshSet *, float *, float))FUN_009D0B40)(mesh, unk4, margin);
    GFx_PackedReader reader(this);
    locals.result = 0;
    void *p = v10(&locals.result);
    unsigned end = reader.end;
    while (reader.pos < end)
    {
        if (!(*reader.data & 7))
        {
            locals.temp = (float)(locals.tolerance * 0.25);
            object.FUN_009D59B0(locals.temp);
            ((void(__thiscall *)(GFxMeshSet *, Object *, void *, int, int, int))FUN_009D3B10)(
                mesh, &object, p, locals.result, 0, (int)*(Input *volatile *)&input);
            object.FUN_009D5830();
            if (reader.pos >= end)
                break;
            if (!(*reader.data & 7))
                ++reader.data;
            else
                reader.FUN_00946CF0();
            ++reader.pos;
            reader.FUN_00945E70();
        }
        else
            reader.FUN_0094A320(&object);
        end = reader.end;
    }
    locals.temp = (float)(locals.tolerance * 0.25);
    object.FUN_009D59B0(locals.temp);
    ((void(__thiscall *)(GFxMeshSet *, Object *, void *, int, int, int))FUN_009D3B10)(
        mesh, &object, p, locals.result, 0, (int)*(Input *volatile *)&input);
    *unk1c.FUN_00946E50(unk14) = (int)mesh;
    object.b.Dispose();
    object.a.Dispose();
}
