#include "GFxMeshSet.h" // verified class header (tools/adopt.py)
struct Obj;
struct Object;
struct ScaleformValue
{
    int pad[20];
    void FUN_009D5810(float);
};
struct FUN_009D0C90
{
    void Dispose();
};
void __fastcall FUN_009D3710(GFxMeshSet *, void *, void *);
struct ScaleformState
{
    char pad[0x168];
    int unk168;
    int unk16c;
    void FUN_009D43F0();
    void FUN_009D4D50();
    float *FUN_009D4EB0(float *, float *);
};
struct GFx_PackedReader
{
    Obj *source;
    unsigned char *data;
    int a, b, c, d;
    unsigned pos, end;
    float scale;
    GFx_PackedReader(Obj *);
    void FUN_0094A320(Object *);
};
struct Obj
{
    char pad[4];
    float bounds[4];
    char pad14[0x18];
    unsigned char flags;
    void FUN_009489C0(GFxMeshSet *, Object *, int *, ScaleformState *);
    void FUN_0094A640(GFxMeshSet *, float, int *, ScaleformState *, float);
};
ScaleformValue *__fastcall FUN_00947160(ScaleformValue *);
void __fastcall FUN_009D0B40(GFxMeshSet *, void *, float *, float);
void __fastcall FUN_00945E70(GFx_PackedReader *);
void __fastcall FUN_00946CF0(GFx_PackedReader *);
void __fastcall FUN_009D5830(ScaleformValue *);
// Processes packed paths into a mesh.
// FUNCTION: 0x0094A640
void Obj::FUN_0094A640(GFxMeshSet *mesh, float value, int *param, ScaleformState *state, float margin)
{
    ScaleformValue out;
    FUN_00947160(&out);
    out.FUN_009D5810(value);
    ((unsigned char *)out.pad)[0x4c] = (flags >> 3) & 1;
    if (flags & 0x10)
        ((void(__thiscall *)(GFxMeshSet *, float *, float))FUN_009D0B40)(mesh, bounds, margin);
    if (state)
    {
        state->FUN_009D43F0();
        if (flags & 0x10)
        {
            struct
            {
                float v0, v1, v2, v3;
            } temp;
            ((void(__thiscall *)(GFxMeshSet *, float *, float))FUN_009D0B40)(
                mesh, state->FUN_009D4EB0(&temp.v0, bounds), margin);
        }
    }
    GFx_PackedReader reader(this);
    unsigned end = reader.end;
    while (reader.pos < end)
    {
        if ((*reader.data & 7) == 0)
        {
            FUN_009489C0(mesh, (Object *)&out, param, state);
            FUN_009D5830(&out);
            if (reader.pos >= end)
                break;
            if ((*reader.data & 7) == 0)
                ++reader.data;
            else
                FUN_00946CF0(&reader);
            ++reader.pos;
            FUN_00945E70(&reader);
        }
        else
            reader.FUN_0094A320((Object *)&out);
        end = reader.end;
    }
    FUN_009489C0(mesh, (Object *)&out, param, state);
    if (state && state->unk16c)
    {
        state->FUN_009D4D50();
        ((void(__thiscall *)(GFxMeshSet *, void *))FUN_009D3710)(mesh, &state->unk168);
    }
    ((FUN_009D0C90 *)((char *)out.pad + 0x1c))->Dispose();
    ((FUN_009D0C90 *)((char *)out.pad + 8))->Dispose();
}
