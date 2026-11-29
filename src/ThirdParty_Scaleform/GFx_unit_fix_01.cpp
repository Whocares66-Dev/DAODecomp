#include <new>
#include "gfx/GThreads.h"
#include "gfx/GMemory.h"
#include "gfx/GFxRandom.h"
#include <windows.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "GFxMeshSet.h"        // verified class header (tools/adopt.py)
#include "GFxScale9GridInfo.h" // verified class header (tools/adopt.py)

struct GFxSwfPathData
{
    struct PathsIterator;
    struct EdgesIterator;
};
struct GFxSwfPathData::PathsIterator
{
    int pad0[5];
    int key[3];
    union {
        signed char stateWord;
        unsigned char state;
    };
    int pad24[2];
    int x, y;
    int pad34[14];
    float scale;
    unsigned char flags;
    PathsIterator(const void *);
    void FUN_00946A30();
};
struct GFxPathData
{
    struct PathsIterator;
};
struct GFxPathData::PathsIterator
{
    const void *source;
    unsigned char *data;
    unsigned a, b, c, d, pos, end;
    float scale;
    PathsIterator(const void *);
    void FUN_00945E70();
    void FUN_00946CF0();
    void FUN_0094A320(void *);
};
struct FUN_009D0C90
{
    int data[5];
    void Dispose();
};
extern "C" void FUN_009D43F0();
extern "C" void FUN_009D4EB0();
typedef void(__thiscall *PrepareGrid)(GFxScale9GridInfo *);
typedef GRectF *(__thiscall *TransformBounds)(GFxScale9GridInfo *, GRectF *, const GRectF *);
struct ReleaseTable
{
    void *unk;
    void(__fastcall *release)(GFxScale9GridInfo *, int);
};
struct GFxCharacter
{
    char pad[0x6a];
    union {
        unsigned char flags;
        struct
        {
            unsigned char a : 3;
            unsigned char cached : 1;
        };
    };
    GFxScale9GridInfo *GetScale9GridInfo(float);
    bool FUN_0097B2A0(float, float);
    void FUN_0097B2E0(float, float, bool);
};
struct GFxConstShapeNoStyles
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14(GRectF *);
    GRectF bounds;
    char pad[0x18];
    unsigned char flags;
    void FUN_00948F80(float *bounds);
    bool FUN_0094ACA0(GFxSwfPathData::PathsIterator *, GFxScale9GridInfo *, float, float);
    unsigned char PointTestLocal(const float *, bool, GFxCharacter *);
};

// From src/ThirdParty_Scaleform/0x004185B0_GWaitCondition_GWaitCondition.cpp
class GWaitConditionImpl
{
  public:
    GWaitConditionImpl() throw();
};
// FUNCTION: 0x004185B0
GWaitCondition::GWaitCondition() throw()
{
    int result;
    if (void *p = GMemory::Alloc(0x20))
    {
        result = (int)new (p) GWaitConditionImpl();
    }
    else
    {
        result = 0;
    }
    pImpl = (GWaitConditionImpl *)result;
}

// From src/ThirdParty_Scaleform/0x00931890_FUN_00931890.cpp
int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);
int **__fastcall FUN_0090F280(int **);
struct Value_931890;
struct ValueVTable_931890
{
    void *unk0;
    void(__thiscall *get)(Value_931890 *, const char *, int **);
    void(__thiscall *set)(Value_931890 *, const char *, const char *);
};
struct Value_931890
{
    ValueVTable_931890 *vtable;
    int unk4;
    void **unk8;
    int unkC;
    int unk10;
    int unk14;
};
struct ContextVTable_931890
{
    void *unk0;
    void *unk4;
    void *unk8;
    Value_931890 *(__thiscall *get)(void *, int);
};
struct Context_931890
{
    char pad0[16];
    ContextVTable_931890 *vtable;
};
// Reads or initializes the random value in a context.
// FUNCTION: 0x00931890
unsigned long FUN_00931890(Context_931890 *context)
{
    char buf[64];
    Value_931890 *value = context->vtable->get(&context->vtable, 32);
    if (value)
    {
        ((void(__fastcall *)(Value_931890 *, int))value->unk8[1])(value, 0);
        if (!value->unk14)
        {
            unsigned long result = GFxRandom::NextRandom();
            FUN_0090B0D0(buf, 64, "%d", result);
            value->vtable->set(value, "random", buf);
            return result;
        }
        int *str;
        FUN_0090F280(&str);
        value->vtable->get(value, "random", &str);
        unsigned long result = strtoul((char *)str + 12, 0, 10);
        int *ptr = str;
        LONG refs = InterlockedExchangeAdd((LONG *)ptr + 2, -1) - 1;
        if (refs)
            return result;
        GMemory::Free(ptr);
        return result;
    }
    return GFxRandom::NextRandom();
}

// From src/ThirdParty_Scaleform/0x0093A6A0_FUN_0093A6A0.cpp
// best attempt, score 0 (0 = match), GPT-6.1 Terra (Codex): Byte-identical best
// uses invented Table_93A6A0 member and incorrectly declares free FUN_00930D10 as a
// member; corrected free declarations add two bytes at +0x43 from the unused
// fastcall EDX argument. Explored register allocation and evaluation ordering;
// a truthful source declaration for FUN_00980310 remains unresolved.
struct RefObj_93A6A0
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct Value_93A6A0
{
    unsigned char type;
    RefObj_93A6A0 *obj;
    int extra[2];
    void FUN_00983360();
};
struct Arg_93A6A0
{
    char pad[0x108];
    int a, b;
};
struct Context_93A6A0
{
    char pad[0x78];
    Arg_93A6A0 *arg;
    void *FUN_00930D10();
};
struct Table_93A6A0
{
    RefObj_93A6A0 *FUN_00980310(const char *, int, unsigned);
};
struct State_93A6A0
{
    char pad[0x23c];
    Table_93A6A0 table;
    char pad2[0x57];
    unsigned char flag;
};
struct Checker_93A6A0
{
    bool FUN_00982F20(Context_93A6A0 *);
};
struct Target_93A6A0
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6c();
    virtual void f70();
    virtual void f74();
    virtual void f78();
    virtual void f7c();
    virtual void f80();
    virtual void f84();
    virtual void f88();
    virtual void f8c(bool);
};

struct GASObject
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual bool SetMember(Context_93A6A0 *, int *, Checker_93A6A0 *, Value_93A6A0 *);
    virtual void f18();
    virtual void f1c();
    virtual void f20(Arg_93A6A0 **, RefObj_93A6A0 **);
    char pad[0x1c];
    State_93A6A0 *state;
    bool FUN_00920270(Arg_93A6A0 **, const char *, Value_93A6A0 *);
};
struct GASGlobalObject : GASObject
{
    bool SetMember(Context_93A6A0 *, int *, Checker_93A6A0 *, Value_93A6A0 *);
};
// Updates the version property and forwards the lookup to GASObject.
// FUNCTION: 0x0093A6A0
bool GASGlobalObject::SetMember(Context_93A6A0 *ctx, int *key, Checker_93A6A0 *check, Value_93A6A0 *value)
{
    Value_93A6A0 v;
    Arg_93A6A0 **arg = &ctx->arg;
    if (*key == ctx->arg->a)
    {
        state->flag = !check->FUN_00982F20(ctx) + 1;
        if (state->flag == 1)
        {
            RefObj_93A6A0 *p = state->table.FUN_00980310("2.2.61", 6, 0);
            ++p->refs;
            v.type = 5;
            v.obj = p;
            ++p->refs;
            FUN_00920270(arg, "gfxVersion", &v);
            if (v.type >= 5)
                v.FUN_00983360();
            if (!--p->refs)
                p->FUN_009802B0();
        }
        else
        {
            check = (Checker_93A6A0 *)state->table.FUN_00980310("gfxVersion", 10, 0);
            RefObj_93A6A0 *&p = *(RefObj_93A6A0 **)&check;
            ++p->refs;
            f20(arg, &p);
            RefObj_93A6A0 *q = p;
            --q->refs;
            if (!q->refs)
                q->FUN_009802B0();
        }
        v.type = 10;
        bool result = GASObject::SetMember(ctx, key, (Checker_93A6A0 *)&v, value);
        if (v.type >= 5)
            v.FUN_00983360();
        return result;
    }
    if (state->flag == 1 && *key == ctx->arg->b)
    {
        Target_93A6A0 *target = (Target_93A6A0 *)ctx->FUN_00930D10();
        if (target)
        {
            Context_93A6A0 *c = ctx;
            target->f8c(check->FUN_00982F20(c));
        }
    }
    return GASObject::SetMember(ctx, key, check, value);
}

// From src/ThirdParty_Scaleform/0x00947B00_FUN_00947B00.cpp
struct Data_947B00
{
    char pad[32];
    unsigned char state;
};
struct Context_947B00
{
    __forceinline int IsEdge() const
    {
        if (data->state == 1)
            return false;
        if ((data->state & 0x80) == 0)
            return false;
        return true;
    }
    Data_947B00 *data;
    int index;
    Context_947B00 *FUN_00946A50(GFxSwfPathData::PathsIterator *);
    void FUN_009459B0(int *);
    int FUN_00947680();
    void FUN_00945810(float *, float *);
};
struct FUN_00947B00_Object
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18(int *, int *);
    bool FUN_00947B00(FUN_00947B00_Object *);
};
// Compares two objects and their sequence of geometry records.
// FUNCTION: 0x00947B00
bool FUN_00947B00_Object::FUN_00947B00(FUN_00947B00_Object *other)
{
    int a = 0, b = 0;
    v18(&a, &b);
    int c = 0, d = 0;
    other->v18(&c, &d);
    if (a != c || b != d)
        return false;
    GFxSwfPathData::PathsIterator x(this), y(other);
    while (x.stateWord != 1)
    {
        if (y.stateWord == 1)
            return false;
        int k[3] = {x.key[0], x.key[1], x.key[2]};
        int l[3] = {y.key[0], y.key[1], y.key[2]};
        if (memcmp(k, l, 12))
            return false;
        Context_947B00 q, p;
        p.FUN_00946A50(&x);
        q.FUN_00946A50(&y);
        float a1, a2, b1, b2;
        p.FUN_00945810(&a1, &a2);
        q.FUN_00945810(&b1, &b2);
        if (a1 != b1 || a2 != b2)
            return false;
        if (p.FUN_00947680() != q.FUN_00947680())
            return false;
        while (p.IsEdge())
        {
            if (!q.IsEdge())
                return false;
            struct Block
            {
                int a, b, c, d, e;
            };
            Block mm, nn;
            p.FUN_009459B0(&mm.a);
            q.FUN_009459B0(&nn.a);
            if (mm.e != nn.e || memcmp(&mm, &nn, mm.e * 4))
                return false;
        }
    }
    return true;
}

// From src/ThirdParty_Scaleform/0x00948F80_FUN_00948F80.cpp
struct Result_948F80
{
    float controlX, controlY;
    float endX, endY;
    bool isCurve;
};

struct Reader_948F80
{
    GFxSwfPathData::PathsIterator *data;
    int count;

    Reader_948F80 *FUN_00946A50(GFxSwfPathData::PathsIterator *);
    void FUN_00945810(float *x, float *y);
    void FUN_00945840(Result_948F80 *, bool);

    __forceinline bool HasEdge() const
    {
        if (data->state != 1)
        {
            if (data->state & 0x80)
                return true;
        }
        return false;
    }
};

__declspec(noinline) inline void Reader_948F80::FUN_00945810(float *x, float *y)
{
    *x = (float)data->x;
    *y = (float)data->y;
    if (data->flags & 0x80)
    {
        *x = *x * data->scale;
        *y = data->scale * *y;
    }
}

__forceinline float Min(float a, float b)
{
    return a < b ? a : b;
}
__forceinline float Max(float a, float b)
{
    return a > b ? a : b;
}

__forceinline void IncludePoint(float *bounds, float x, float y)
{
    bounds[0] = Min(bounds[0], x);
    bounds[1] = Min(bounds[1], y);
    bounds[2] = Max(bounds[2], x);
    bounds[3] = Max(bounds[3], y);
}

__forceinline float Extremum(float start, float control, float end)
{
    float denominator = 2.0 * control - start - end;
    return denominator == 0.0f ? -1.0f : (control - start) / denominator;
}

__forceinline float Lerp(float start, float end, float t)
{
    return start + (end - start) * t;
}

__forceinline void BoundPath(float *bounds, GFxSwfPathData::PathsIterator &path)
{
    struct
    {
        Result_948F80 edge;
        Reader_948F80 reader;
    } segment;
    Reader_948F80 &reader = segment.reader;
    Result_948F80 &edge = segment.edge;
    reader.FUN_00946A50(&path);

    float x, y;
    reader.FUN_00945810(&x, &y);
    IncludePoint(bounds, x, y);
    while (reader.HasEdge())
    {
        reader.FUN_00945840(&edge, false);
        if (edge.isCurve)
        {
            float t = Extremum(x, edge.controlX, edge.endX);
            if (t > 0.0f && t < 1.0f)
            {
                float curveX = Lerp(x, edge.controlX, t);
                float curveY = Lerp(y, edge.controlY, t);
                curveX = Lerp(curveX, Lerp(edge.controlX, edge.endX, t), t);
                curveY = Lerp(curveY, Lerp(edge.controlY, edge.endY, t), t);
                IncludePoint(bounds, curveX, curveY);
            }
            t = Extremum(y, edge.controlY, edge.endY);
            if (t > 0.0f && t < 1.0f)
            {
                float curveX = Lerp(x, edge.controlX, t);
                float curveY = Lerp(y, edge.controlY, t);
                curveX = Lerp(curveX, Lerp(edge.controlX, edge.endX, t), t);
                curveY = Lerp(curveY, Lerp(edge.controlY, edge.endY, t), t);
                IncludePoint(bounds, curveX, curveY);
            }
        }
        IncludePoint(bounds, edge.endX, edge.endY);
        x = edge.endX;
        y = edge.endY;
    }
}

// Computes the shape's bounds from path endpoints and interior quadratic
// extrema.
// FUNCTION: 0x00948F80
void GFxConstShapeNoStyles::FUN_00948F80(float *bounds)
{
    bounds[0] = 10000000000.0f;
    bounds[1] = 10000000000.0f;
    bounds[2] = -10000000000.0f;
    bounds[3] = -10000000000.0f;
    __declspec(align(8)) GFxSwfPathData::PathsIterator path(this);
    while (path.state != 1)
    {
        if (path.state == 2)
            path.FUN_00946A30();
        else
            BoundPath(bounds, path);
    }
}

// From src/ThirdParty_Scaleform/0x0094A210_FUN_0094A210.cpp
struct Point
{
    float x, y;
};
struct ArrayData
{
    unsigned size, capacity, unk8;
    Point **pages;
};
struct Count
{
    int unk0, count;
};
struct Object_94A210
{
    int pad0[2];
    ArrayData array;
    int pad18[6];
    Count *count;
};
struct Result_94A210
{
    float x1, y1, x2, y2;
    bool flag;
};
struct ScaleformObject
{
    int pad0[5];
    int unk14, unk18, unk1C;
    unsigned char state;
    void FUN_0094A210(Object_94A210 *);
};
struct GFxSwfPathData::EdgesIterator
{
    ScaleformObject *data;
    int count;
    EdgesIterator *FUN_00946A50(ScaleformObject *);
    void GetMoveXY(float *, float *);
    void FUN_00945840(Result_94A210 *, bool);
    __forceinline bool Done()
    {
        return data->state == 1 || !(data->state & 0x80);
    }
};
void __fastcall FUN_00947070(ArrayData *, void *, unsigned);
void __fastcall FUN_009D6050(Object_94A210 *, void *, int, int, int, float, float);
void __fastcall FUN_009D63C0(Object_94A210 *, void *, float, float, float, float);
// Reads segments and appends their coordinates to the output.
// FUNCTION: 0x0094A210
void ScaleformObject::FUN_0094A210(Object_94A210 *out)
{
    GFxSwfPathData::EdgesIterator reader;
    Point p;
    float y;
    Result_94A210 result;
    reader.FUN_00946A50(this);
    reader.GetMoveXY(&p.x, &y);
    ((void(__thiscall *)(Object_94A210 *, int, int, int, float, float))FUN_009D6050)(out, unk14 - 1, unk18 - 1,
                                                                                     unk1C - 1, p.x, y);
    while (!reader.Done())
    {
        reader.FUN_00945840(&result, false);
        if (result.flag)
            ((void(__thiscall *)(Object_94A210 *, float, float, float, float))FUN_009D63C0)(out, result.x1, result.y1,
                                                                                            result.x2, result.y2);
        else
        {
            p.x = result.x2;
            p.y = result.y2;
            ArrayData *arr = &out->array;
            unsigned page = arr->size >> 8;
            if (page >= arr->capacity)
                ((void(__thiscall *)(ArrayData *, unsigned))FUN_00947070)(arr, page);
            arr->pages[page][arr->size & 255] = p;
            ++arr->size;
            ++out->count->count;
        }
    }
}

// From src/ThirdParty_Scaleform/0x0094A640_FUN_0094A640.cpp
struct Obj;
struct Object_94A640;
struct Value_94A640
{
    int pad[20];
    void FUN_009D5810(float);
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
struct Obj
{
    char pad[4];
    float bounds[4];
    char pad14[0x18];
    unsigned char flags;
    void FUN_009489C0(GFxMeshSet *, Object_94A640 *, int *, ScaleformState *);
    void FUN_0094A640(GFxMeshSet *, float, int *, ScaleformState *, float);
};
Value_94A640 *__fastcall FUN_00947160(Value_94A640 *);
void __fastcall FUN_009D0B40(GFxMeshSet *, void *, float *, float);
void __fastcall FUN_00945E70(GFxPathData::PathsIterator *);
void __fastcall FUN_00946CF0(GFxPathData::PathsIterator *);
void __fastcall FUN_009D5830(Value_94A640 *);
// Processes packed paths into a mesh.
// FUNCTION: 0x0094A640
void Obj::FUN_0094A640(GFxMeshSet *mesh, float value, int *param, ScaleformState *state, float margin)
{
    Value_94A640 out;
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
    GFxPathData::PathsIterator reader(this);
    unsigned end = reader.end;
    while (reader.pos < end)
    {
        if ((*reader.data & 7) == 0)
        {
            FUN_009489C0(mesh, (Object_94A640 *)&out, param, state);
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
            reader.FUN_0094A320((Object_94A640 *)&out);
        end = reader.end;
    }
    FUN_009489C0(mesh, (Object_94A640 *)&out, param, state);
    if (state && state->unk16c)
    {
        state->FUN_009D4D50();
        ((void(__thiscall *)(GFxMeshSet *, void *))FUN_009D3710)(mesh, &state->unk168);
    }
    ((FUN_009D0C90 *)((char *)out.pad + 0x1c))->Dispose();
    ((FUN_009D0C90 *)((char *)out.pad + 8))->Dispose();
}

// From src/ThirdParty_Scaleform/0x0094A7D0_FUN_0094A7D0.cpp
struct Source_94A7D0
{
    int pad0[0x2c / 4];
    unsigned flags;
    int pad30[3];
    unsigned value3c, value40, value44, value48;
    unsigned char resultFlag;
    void FUN_009D5810(float);
};
struct ScaleformValue;
struct ScaleformValue
{
    float value, squaredQuarter;
    int pad8[0x24 / 4];
    unsigned char flags;
    int pad30[0x1c / 4];
    unsigned char resultFlag;
    void FUN_0094A7D0(Source_94A7D0 *, float);
};
void __fastcall FUN_009D5830(void *);

// FUNCTION: 0x0094A7D0
void ScaleformValue::FUN_0094A7D0(Source_94A7D0 *source, float value)
{
    FUN_009D5830(source);
    source->FUN_009D5810(value);
    source->resultFlag = (unsigned char)((this->flags >> 3) & 1);
    GFxPathData::PathsIterator target(this);
    while (target.pos < target.end)
        target.FUN_0094A320(source);
}

// From src/ThirdParty_Scaleform/0x0094A830_FUN_0094A830.cpp
// GMemory::Alloc, whose declaration is absent from GFxMeshSet.h.
void *__stdcall FUN_00419220(unsigned);
struct Object_94A830;
void __fastcall FUN_009D0B40(GFxMeshSet *, void *, float *, float);
void __fastcall FUN_009D3B10(GFxMeshSet *, void *, Object_94A830 *, void *, int, int, int);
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
struct Value_94A830
{
    int data[2];
    void FUN_009D5810(float);
};
struct Object_94A830
{
    Value_94A830 value;
    FUN_009D0C90 a, b;
    int rest[7];
    void FUN_009D59B0(float);
    void FUN_009D5830();
};
Object_94A830 *__fastcall FUN_00947160(Object_94A830 *);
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
    Object_94A830 object;
    FUN_00947160(&object);
    object.value.FUN_009D5810(locals.tolerance);
    *((unsigned char *)&object + 0x4c) = (flags >> 3) & 1;
    if (flags & 0x10)
        ((void(__thiscall *)(GFxMeshSet *, float *, float))FUN_009D0B40)(mesh, unk4, margin);
    GFxPathData::PathsIterator reader(this);
    locals.result = 0;
    void *p = v10(&locals.result);
    unsigned end = reader.end;
    while (reader.pos < end)
    {
        if (!(*reader.data & 7))
        {
            locals.temp = (float)(locals.tolerance * 0.25);
            object.FUN_009D59B0(locals.temp);
            ((void(__thiscall *)(GFxMeshSet *, Object_94A830 *, void *, int, int, int))FUN_009D3B10)(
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
    ((void(__thiscall *)(GFxMeshSet *, Object_94A830 *, void *, int, int, int))FUN_009D3B10)(
        mesh, &object, p, locals.result, 0, (int)*(Input *volatile *)&input);
    *unk1c.FUN_00946E50(unk14) = (int)mesh;
    object.b.Dispose();
    object.a.Dispose();
}

// From src/ThirdParty_Scaleform/0x0094C540_GFxConstShapeNoStyles_PointTestLocal.cpp
// FUNCTION: 0x0094C540
unsigned char GFxConstShapeNoStyles::PointTestLocal(const float *point, bool test, GFxCharacter *character)
{
    GFxScale9GridInfo *grid = 0;
    if (character && (character->flags & 1))
    {
        grid = character->GetScale9GridInfo(1.0f);
        if (grid)
            reinterpret_cast<PrepareGrid>(FUN_009D43F0)(grid);
    }
    GRectF r;
    r.Left = bounds.Left;
    r.Top = bounds.Top;
    r.Right = bounds.Right;
    r.Bottom = bounds.Bottom;
    if (!(flags & 0x10))
        vf14(&r);
    if (grid)
    {
        GRectF temp;
        GRectF *p = reinterpret_cast<TransformBounds>(FUN_009D4EB0)(grid, &temp, &r);
        float y = p->Top, x2 = p->Right, y2 = p->Bottom;
        r.Left = p->Left;
        r.Top = y;
        r.Right = x2;
        r.Bottom = y2;
    }
    bool outside = !(point[0] <= r.Right && point[0] >= r.Left && point[1] <= r.Bottom && !(point[1] < r.Top));
    if (outside)
    {
        if (grid)
            grid->Release();
        return 0;
    }
    if (!test)
    {
        if (grid)
            grid->Release();
        return true;
    }
    if (character && !grid && character->FUN_0097B2A0(point[0], point[1]))
        return character->cached;
    GFxSwfPathData::PathsIterator target(this);
    bool result = FUN_0094ACA0(&target, grid, point[0], point[1]);
    if (character)
        character->FUN_0097B2E0(point[0], point[1], result);
    if (grid)
        grid->Release();
    return result;
}

// From src/ThirdParty_Scaleform/0x0094C720_GFxShapeNoStyles_PointTestLocal.cpp
struct GFxShapeNoStyles;
struct GFxShapeNoStyles
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14(GRectF *);
    GRectF bounds;
    char pad[0x18];
    unsigned char flags;
    bool FUN_0094B2E0(GFxPathData::PathsIterator *, GFxScale9GridInfo *, float, float);
    unsigned char PointTestLocal(const float *, bool, GFxCharacter *);
};
// FUNCTION: 0x0094C720
unsigned char GFxShapeNoStyles::PointTestLocal(const float *point, bool test, GFxCharacter *character)
{
    GFxScale9GridInfo *grid = 0;
    if (character && (character->flags & 1))
    {
        grid = character->GetScale9GridInfo(1.0f);
        if (grid)
            reinterpret_cast<PrepareGrid>(FUN_009D43F0)(grid);
    }
    GRectF r;
    r.Left = bounds.Left;
    r.Top = bounds.Top;
    r.Right = bounds.Right;
    r.Bottom = bounds.Bottom;
    if (!(flags & 0x10))
        vf14(&r);
    if (grid)
    {
        GRectF temp;
        GRectF *p = reinterpret_cast<TransformBounds>(FUN_009D4EB0)(grid, &temp, &r);
        float y = p->Top, x2 = p->Right, y2 = p->Bottom;
        r.Left = p->Left;
        r.Top = y;
        r.Right = x2;
        r.Bottom = y2;
    }
    bool outside = !(point[0] <= r.Right && point[0] >= r.Left && point[1] <= r.Bottom && !(point[1] < r.Top));
    if (outside)
    {
        if (grid)
            grid->Release();
        return 0;
    }
    if (!test)
    {
        if (grid)
            grid->Release();
        return true;
    }
    if (character && !grid && character->FUN_0097B2A0(point[0], point[1]))
        return character->cached;
    GFxPathData::PathsIterator target(this);
    bool result = FUN_0094B2E0(&target, grid, point[0], point[1]);
    if (character)
        character->FUN_0097B2E0(point[0], point[1], result);
    if (grid)
        grid->Release();
    return result;
}
