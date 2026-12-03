#include "gfx/GMatrix2D.h"
#include "gfx/GRefCount.h"
#include "GFxResource.h" // verified class header (tools/adopt.py)
#include <math.h>

float FUN_009445E0(float, float, float, float);

// best attempt, score 4 (0 = match), Claude Haiku (subscription): NAME:
// 0x009779B0 ?SetIdentity@GMatrix2D@@QAEXXZ cannot be right because the address
// library gives the callee the raw mangled symbol as its name, and the checker
// wants the declaration spelled exactly that way, which C++ cannot declare as a
// member. Declared as GMatrix2D::SetIdentity (a member of GMatrix2D, no stack
// args, plain ret) the bytes match: 0 bytes differ, score 4, the only remaining
// problem is that name check. The function itself: thiscall member at
// 0x00944410 that calls the callee on this+4 and returns this (push esi; mov
// esi,ecx; lea ecx,[esi+4]; call; mov eax,esi; pop esi; ret). Its owning class
// is unknown (stand-in GFxStandIn with unk0 and GMatrix2D matrix at +4; the
// name FUN_00944410 is unproposed). Best candidate in best.cpp.

class GFxStandIn
{
  public:
    int unk0;
    GMatrix2D matrix; // at +4
    GFxStandIn *FUN_00944410();
};

struct Src
{
    char pad0[0x10];
    float f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c, f50, f54, f58, f5c, f60;
    // Writes 19 floats of the object (skipping +0x28 and +0x34) to a buffer.
    void FUN_00944440(float *out);
};

class GFxShapeBase
{
  public:
    int vfunction11(int *out);
};

struct ScaleformObject
{
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    char unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    float unk6C;
    char unk70;
    ScaleformObject &FUN_00944BD0(const ScaleformObject &);
};
// Copies the fields of an object, preserving its first word.

struct FUN_00945810_Data
{
    int pad0[0x2c / 4];
    int width;
    int height;
    int pad34[0x6c / 4 - 0x34 / 4];
    float scale;
    unsigned char flags;
};

struct FUN_00945810_Object
{
    FUN_00945810_Data *data;
    void GetSize(float *width, float *height);
};

struct Data
{
    char pad0[0x20];
    unsigned char type;
    char pad21[0xb];
    int x, y;
    char pad34[0x20];
    int dx2, dy2, dx1, dy1, dx, dy;
    float scale;
    unsigned char flags;
    void FUN_00944C90();
};
struct Result
{
    float x1, y1, x2, y2;
    bool flag;
};
struct Reader
{
    Data *data;
    int count;
    void FUN_00945840(Result *, bool);
};
// Reads a line or curve segment and advances the stream.

// From src/ThirdParty_Scaleform/0x00944420_FUN_00944420.cpp
// FUNCTION: 0x00944420
int __fastcall FUN_00944420(const char *value)
{
    if (*value != 'A' && *value != 'C')
    {
        return 0;
    }
    return 1;
}
