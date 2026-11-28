#pragma once
#include "GRefCountBase.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "gfx/GFxShapeBase.h"
class GFxShapeNoStyles;
class GFxPathData;
class GFxConstShapeNoStyles;
class GFxSwfPathData;
struct PathSource;
struct Input;
struct InputRecord;
struct Result
{
    union {
        float x;
        float x1;
    };
    union {
        float y;
        float y1;
    };
    union {
        float a;
        float x2;
    };
    union {
        float b;
        float y2;
    };
    union {
        unsigned char c;
        bool flag;
    };
};
struct PathData
{
    unsigned unk0;
    unsigned *ptr;
    char pad8[0x10];
    unsigned pos, end;
    char pad20[4];
    PathData(PathSource *);
    void FUN_00946C10(unsigned *, unsigned *, unsigned *);
    void FUN_00946C10(float *, float *, unsigned *);
    void FUN_00946CB0(InputRecord *);
};
struct PathCursor
{
    int unk0;
    union {
        int unk4;
        unsigned pos;
    };
    union {
        int unk8;
        unsigned end;
    };
    union {
        int count;
        int x;
    };
    union {
        int unk10;
        int y;
    };
    int unk14, unk18, unk1c, unk20;
    float scale;
    PathCursor()
    {
    }
    PathCursor(PathData *);
    void FUN_00945AF0(Result *, bool);
};
typedef PathCursor Stream;
struct State
{
    int data[10];
    State *FUN_00946AB0(Input *);
};
void __fastcall FUN_00947120(unsigned *);
struct Styles
{
    int a, b, c;
};
struct ScaleformObject
{
    int unk0, unk4;
    int pad8[3];
    Styles styles;
    signed char state;
    char pad21[0xb];
    int unk2c, unk30;
    void FUN_00946A30();
    void FUN_009475D0();
    __forceinline void Next()
    {
        signed char v = *(volatile signed char *)&state;
        if (v == 1)
            return;
        if (v == 2)
            FUN_00946A30();
        else
            FUN_009475D0();
    }
    ScaleformObject *FUN_00946A50(ScaleformObject *);
};
struct SwfIteratorData
{
    SwfIteratorData(int) throw();
    char pad0[0x14];
    int unk14, unk18, unk1C;
    unsigned char unk20;
    char pad21[0x74 - 0x21];
};
struct FUN_00945810_Object
{
    int unk0, unk4;
    FUN_00945810_Object() : unk0(0), unk4(0)
    {
    }
    void GetSize(float *, float *);
};
struct Reader
{
    ScaleformObject *data;
    int count;
    void FUN_00945840(Result *, bool);
    __forceinline bool End() const
    {
        if (data->state == 1)
            return true;
        if (!(data->state & 0x80))
            return true;
        return false;
    }
};
struct Record
{
    int type;
    float x1, y1, x2, y2;
    int flag;
};
template <class S, class P> class GFxVirtualPathIterator;
template <> class GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData> : public GFxShapeBase::PathsIterator
{
  public:
    PathData data;
    PathCursor cur;
    unsigned state;
    float fx, fy;
    float a, b;
    unsigned c;
    GFxVirtualPathIterator(PathSource *) throw();
    virtual bool GetNext(StateInfo *);
};
template <> class GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData> : public GFxShapeBase::PathsIterator
{
  public:
    SwfIteratorData data;
    FUN_00945810_Object bounds;
    int unk8C;
    float unk90, unk94;
    int unk98, unk9C, unkA0;
    GFxVirtualPathIterator(int) throw();
    virtual bool GetNext(StateInfo *);
    __forceinline void Advance();
};
