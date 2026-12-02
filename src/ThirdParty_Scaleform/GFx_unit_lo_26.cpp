#include <math.h>
#include "GFxMeshSet.h" // verified class header (tools/adopt.py)

template <class T> struct GPoint
{
    T x, y;
    GPoint(T a, T b) : x(a), y(b)
    {
    }
    GPoint()
    {
    }
};
struct GMatrix2D
{
    float M[2][3];
    void SetIdentity();
    void Transform(GPoint<float> *, const GPoint<float> &) const;
};
struct Entry
{
    char data[40];
    void FUN_009D0350(void *, void *, float, int);
};
struct Arg;
struct Runs;
struct PointArray
{
    void FUN_009D59B0(float);
    void FUN_009D5860(float *, float *, float *, float *);
};
struct ScaleformState
{
    char pad[100];
    char unk64;
    void FUN_009D5140(Runs *, Entry *, unsigned);
};
void __fastcall FUN_009D3840(GFxMeshSet *, void *, const void *);
void __fastcall FUN_009D3B10(GFxMeshSet *, void *, PointArray *, Entry *, unsigned, void *, int);
struct Result
{
    int data[84];
    void FUN_009D5230(ScaleformState *, float *, float, int);
};
struct Obj
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual Entry *f10(unsigned *);
    char pad[0x28];
    unsigned char flags;
    int FUN_009461D0(PointArray *);
    void FUN_009489C0(GFxMeshSet *, PointArray *, int *, ScaleformState *);
};
void FUN_00945FA0(PointArray *, ScaleformState *);
void __fastcall FUN_009D5860(PointArray *, void *, float *, float *, float *, float *);
// Processes mesh entries and appends a transformed result when needed.
// From src/ThirdParty_Scaleform/0x009489C0_FUN_009489C0.cpp
// FUNCTION: 0x009489C0
void Obj::FUN_009489C0(GFxMeshSet *mesh, PointArray *points, int *param, ScaleformState *state)
{
    struct Locals
    {
        unsigned count;
        GPoint<float> out;
        float bounds[4];
        GMatrix2D m;
        struct
        {
            int unk;
            GMatrix2D matrix;
            int tail[2];
        } transform;
        Result result;
    } v;
    v.transform.matrix.SetIdentity();
    v.count = 0;
    Entry *entries = 0;
    if (flags & 0x40)
        entries = f10(&v.count);
    if (flags & 0xc0)
    {
        if (!state)
            goto ordinary;
        if (state->unk64)
        {
            int index = FUN_009461D0(points);
            if (index >= 0)
            {
                entries[index].FUN_009D0350(&v.transform, param, 1.0f, 0);

                v.m.M[0][0] = v.transform.matrix.M[0][0];
                v.m.M[0][1] = v.transform.matrix.M[0][1];
                v.m.M[1][0] = v.transform.matrix.M[1][0];
                v.m.M[1][1] = v.transform.matrix.M[1][1];
                v.m.M[1][2] = v.m.M[0][2] = 0;

                v.m.Transform(&v.out, GPoint<float>(1.0f, 0.0f));
                if (!(fabs(v.out.x) > 0.000001f && fabs(v.out.y) > 0.000001f))
                {

                    points->FUN_009D5860(&v.bounds[0], &v.bounds[1], &v.bounds[2], &v.bounds[3]);

                    v.result.FUN_009D5230(state, v.bounds, mesh->unkC, index);
                    ((void(__thiscall *)(GFxMeshSet *, const void *))FUN_009D3840)(mesh, &v.result);
                    return;
                }
            }
        }
    }
    if (state)
    {
        state->FUN_009D5140((Runs *)points, entries, v.count);
        FUN_00945FA0(points, state);
    }
ordinary:
    points->FUN_009D59B0((float)(mesh->unk8 * 0.25));
    ((void(__thiscall *)(GFxMeshSet *, PointArray *, Entry *, unsigned, void *, int))FUN_009D3B10)(
        mesh, points, entries, v.count, param, *param);
}
