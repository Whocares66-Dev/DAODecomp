#include <windows.h>
#include <string.h>
#include "dao_vc8_intrin.h"
#include "gfx/GFxLoadProcess.h"
#include "GFxLineStyle.h"

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() {}
    Vector4f(const Vector4f& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
}

namespace GraphicsStructures {
class Object {
public:
    Math::Vector4f GetPlace();
private:
    int pad0[0x4 / 4];
    Math::Vector4f place;
};
}

typedef struct {
    virtual void vfunction0(unsigned int);
    char pad4[0x14];
    volatile LONG unk18;
} RefCountedObject;

// Decrements the reference count and destroys the object when it reaches zero.

class GFxConstShapeNoStyles {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual int v17();
 char pad4[0x2c]; unsigned char* unk30;
 bool FUN_00947B00(GFxConstShapeNoStyles*);
 unsigned char FUN_00948B90(GFxConstShapeNoStyles*);
};
unsigned FUN_00945A50(const unsigned char*);
// Compares shape data, delegating styled shapes to the other comparison.

class GFxArrayData {
public:
    GFxLineStyle* data;
    unsigned size;
    unsigned capacity;
    void FUN_00947970(unsigned newSize);
};

void FUN_009105E0(char* log, const char* format, ...);
void FUN_00910580(char* log, const char* format, ...);

// Reads line styles into the shape's optional array and returns their starting stream position.

struct ScaleformValue {
    float value;
    float squaredQuarter;
    int pad[17];
    unsigned char flag4c;
    void FUN_009D5810(float value);
};

void __fastcall FUN_009D5830(void* p);

// Walker local: its done flag is the byte at +0x20.
struct FUN_0094A5E0_Iter {
    int pad[8];
    unsigned char done;
    int tail[0x14];
    void FUN_00947220(void* owner);
    void FUN_0094A210(ScaleformValue* v);
};

struct FUN_0094A5E0_Type {
    int pad[11];
    unsigned char flags2C;
    void FUN_0094A5E0(ScaleformValue* v, float f);
};

// Resets the value, stores bit 3 of this+0x2c at v+0x4c, then runs the walker until done.

class GFxShapeBase {
public:
    virtual ~GFxShapeBase();
    volatile float unk04, unk08, unk0C, unk10;
    volatile int unk14;
    volatile long unk18;
    volatile int unk1C, unk20, unk24, unk28;
    volatile char unk2C, unk2D;
    GFxShapeBase();
};
// Initializes the shape base's reference count, bounds, and state.

// From src/ThirdParty_Scaleform/0x00948970_FUN_00948970.cpp
// FUNCTION: 0x00948970
Math::Vector4f GraphicsStructures::Object::GetPlace()
{
    return place;
}

// From src/ThirdParty_Scaleform/0x00948990_FUN_00948990.cpp
// FUNCTION: 0x00948990
void __fastcall FUN_00948990(RefCountedObject* p)
{
    if (InterlockedExchangeAdd(&p->unk18, -1) - 1 == 0 && p)
        p->vfunction0(1);
}

// From src/ThirdParty_Scaleform/0x00948B90_FUN_00948B90.cpp
// FUNCTION: 0x00948B90
unsigned char GFxConstShapeNoStyles::FUN_00948B90(GFxConstShapeNoStyles* other) {
 if (!other->v17()) {
 unsigned char* a = unk30;
 unsigned len = FUN_00945A50(a);
 unsigned char* b = other->unk30;
 if (len != FUN_00945A50(b)) return false;
 if (memcmp(a,b,len)) return 0; return 1;
 }
 return FUN_00947B00(other);
}

// From src/ThirdParty_Scaleform/0x009495E0_FUN_009495E0.cpp
// FUNCTION: 0x009495E0
int GFx_ReadLineStyles(GFxArrayData* array, GFxLoadProcess* load, int tag) {
    unsigned count = load->ReadU8();
    char* log = (char*)static_cast<GFxLogBase<GFxLoadProcess>*>(load);
    FUN_009105E0(log, "  GFx_ReadLineStyles: count = %d\n", count);
    if (count == 255) {
        count = load->ReadU16();
        FUN_009105E0(log, "  GFx_ReadLineStyles: count2 = %d\n", count);
    }

    int pos = load->GetStream()->Tell();
    if (array) {
        unsigned old = array->size;
        array->FUN_00947970(old + count);
        for (unsigned i = 0; i < count; ++i) {
            load->AlignStream();
            ((GFxArrayData* volatile&)array)->data[old + i].Read(load, (GFxTagType)(int volatile&)tag);
        }
    } else if (count > 0) {
        FUN_00910580(log, "Error: GFx_ReadLineStyles, trying to read %d linestyles into no-style shape\n", count);
    }
    return pos;
}

// From src/ThirdParty_Scaleform/0x0094A5E0_FUN_0094A5E0.cpp
// FUNCTION: 0x0094A5E0
void FUN_0094A5E0_Type::FUN_0094A5E0(ScaleformValue* v, float f)
{
    FUN_009D5830(v);
    v->FUN_009D5810(f);
    v->flag4c = (flags2C >> 3) & 1;
    FUN_0094A5E0_Iter it;
    it.FUN_00947220(this);
    while (it.done != 1) {
        it.FUN_0094A210(v);
    }
}

// From src/ThirdParty_Scaleform/0x0094B950_FUN_0094B950.cpp
// FUNCTION: 0x0094B950
GFxShapeBase::GFxShapeBase() {
    InterlockedExchange(&unk18, 1);
    unk20 = 0x80000000;
    unk24 = 0;
    unk28 = 0;
    unk1C = 0x7fffffff;
    unk04 = 0.0;
    unk08 = 0.0;
    unk0C = 0.0;
    unk10 = 0.0;
    unk2C = 0;
    unk2D = 0;
    unk14 = 0x7fffffff;
}
