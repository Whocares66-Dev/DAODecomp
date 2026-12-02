#include "GFxMeshSet.h" // verified class header (tools/adopt.py)

struct ScaleformSettings00947160
{
    int data[0x13];
    unsigned char flag;
};
struct ScaleformValue
{
    void FUN_009D5810(float);
};
struct FUN_009D0C90
{
    void Dispose();
};
struct PointArray
{
};
struct Object
{
};
struct Source
{
};
struct ScaleformState
{
    char pad[0x168];
    Source source;
    int unk16c;
    void FUN_009D43F0();
    void FUN_009D4D50();
    float *FUN_009D4EB0(float *, const float *);
};
void __fastcall FUN_009D3710(GFxMeshSet *, void *, Source *);
struct Obj
{
    char pad[4];
    float bounds[4];
    char pad14[0x18];
    unsigned char flags;
    void FUN_009489C0(GFxMeshSet *, PointArray *, int *, ScaleformState *);
    void FUN_0094A480(GFxMeshSet *, float, int *, ScaleformState *, float);
};
struct ScaleformObject
{
    int pad[8];
    unsigned char state;
    void FUN_00947220(Obj *);
    void FUN_00946A30();
    void FUN_009475D0();
    void FUN_0094A210(Object *);
};
ScaleformSettings00947160 *__fastcall FUN_00947160(ScaleformSettings00947160 *);
void __fastcall FUN_009D0B40(ScaleformState *, void *, float *, float);
void __fastcall FUN_009D5830(void *);
// Builds and processes the object's mesh using the supplied state.
// From src/ThirdParty_Scaleform/0x0094A480_FUN_0094A480.cpp
// FUNCTION: 0x0094A480
void Obj::FUN_0094A480(GFxMeshSet *mesh, float value, int *param, ScaleformState *state, float margin)
{
    struct Locals
    {
        ScaleformSettings00947160 settings;
        float bounds[4];
        ScaleformObject iter;
        int rest[0x14];
    } v;
    FUN_00947160(&v.settings);
    ((ScaleformValue *)&v.settings)->FUN_009D5810(value);
    v.settings.flag = (flags >> 3) & 1;
    if (flags & 0x10)
        ((void(__thiscall *)(GFxMeshSet *, float *, float))FUN_009D0B40)(mesh, bounds, margin);
    if (state)
    {
        state->FUN_009D43F0();
        if (flags & 0x10)
            ((void(__thiscall *)(GFxMeshSet *, float *, float))FUN_009D0B40)(
                mesh, state->FUN_009D4EB0(v.bounds, bounds), margin);
    }
    v.iter.FUN_00947220(this);
    while (v.iter.state != 1)
    {
        if (v.iter.state == 2)
        {
            FUN_009489C0(mesh, (PointArray *)&v.settings, param, state);
            FUN_009D5830(&v.settings);
            if (v.iter.state == 1)
                break;
            if (v.iter.state == 2)
                v.iter.FUN_00946A30();
            else
                v.iter.FUN_009475D0();
        }
        else
            v.iter.FUN_0094A210((Object *)&v.settings);
    }
    FUN_009489C0(mesh, (PointArray *)&v.settings, param, state);
    if (state && state->unk16c)
    {
        state->FUN_009D4D50();
        ((void(__thiscall *)(GFxMeshSet *, Source *))FUN_009D3710)(mesh, &state->source);
    }
    ((FUN_009D0C90 *)((char *)&v.settings + 0x1c))->Dispose();
    ((FUN_009D0C90 *)((char *)&v.settings + 8))->Dispose();
}
