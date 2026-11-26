
class GMemory { public: static void __stdcall Free(void*); };
struct Local {
    void* ptr; int unk4, unk8;
    __declspec(noalias) void FUN_00934BF0(int);
};
struct ResourceData { int pad[5]; int unk14; };
struct Resource {
    int pad[4]; ResourceData* unk10;
    __declspec(noalias) void FUN_0093DF70(int, int, int, int, Local*, int);
    void FUN_00943160(int);
};
__forceinline void Parse(Resource* self, int arg, int value, Local* local) { local->ptr = 0; local->unk4 = 0; local->unk8 = 0; self->FUN_0093DF70(arg, 0, value, 0, local, 0); }
__forceinline void* ParseResource(Resource* self, int arg, int value) {
    Local local;
    Parse(self, arg, value, &local);
    local.FUN_00934BF0(0);
    return local.ptr;
}
// Parses a resource using a temporary buffer and frees it.

// Sets a signed 16-bit value and its negative-state flag.
class ScaleformValue {
public:
    unsigned short unk00, value, unk04, flags;
    void FUN_009431C0(int value);
};

// Sums the float field of an array of 8-byte entries held by the object (entries at +0, count at +4).

struct SumEntry { int key; float value; };
struct SumHolder { SumEntry* entries; int count; };

// Returns the sum of the values of the entries, one float store per addition.

class GFxStaticTextCharacterDef {
public:
    int pad0[4];
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    int vfunction5(float* bounds, int unk1, int unk2);
};

struct Source { int FUN_00915F70(int); int FUN_00916080(int); };
struct Pair { int x; float y; };
struct FUN_00943420_Context { Pair* data; void FUN_00943320(int); void FUN_00943420(Source*, int, int, int); };
// Reads pairs of values from a source into a resized array.

struct Src943A50 {
    char pad[0x10];
    unsigned char b10, b11, b12, b13, b14, b15, b16;
    char pad17[5];
    unsigned short w1c;
    unsigned short w1e;
    unsigned int d20;
};
struct Obj943A50 {
    char pad[7];
    unsigned char b7, b8, b9, bA;
    char padB[8];
    unsigned char b13, b14, b15, b16;
    char pad17;
    unsigned int d18;
    unsigned short w1c;
    unsigned short w1e;
    void Copy(const Src943A50& src);
};

class GFxStaticTextCharacter {
public:
    char pad0[0x13c];
    unsigned char flags13c;
    void vfunction27(bool on, int unused);
};

struct Data {
    int unk00, unk04, unk08, unk0C, unk10;
    int pad14;
    volatile float unk18, unk1C;
    float unk20;
    unsigned short unk24;
    Data* Init();
};

// From src/ThirdParty_Scaleform/0x00943160_FUN_00943160.cpp
// FUNCTION: 0x00943160
void Resource::FUN_00943160(int arg) {
    void* ptr = ParseResource(this, arg, unk10->unk14);
    if (ptr) GMemory::Free(ptr);
}

// From src/ThirdParty_Scaleform/0x009431C0_FUN_009431C0.cpp
// FUNCTION: 0x009431C0
void ScaleformValue::FUN_009431C0(int value)
{
    if (value >= 0) {
        flags &= 0xffbf;
        this->value = (unsigned short)value;
    } else {
        flags |= 0x40;
        this->value = (unsigned short)-value;
    }
}

// From src/ThirdParty_Scaleform/0x009431F0_FUN_009431F0.cpp
// FUNCTION: 0x009431F0
float __fastcall FUN_009431F0(SumHolder* h)
{
    float sum = 0.0f;
    int count = h->count;
    unsigned i = 0;
    if (count >= 4) {
        int rounds = (unsigned)(count - 4) >> 2;
        float* pf = (float*)((char*)h->entries + 0xc);
        rounds = rounds + 1;
        i = rounds * 4;
        do {
            sum = pf[-2] + sum;
            sum = sum + pf[0];
            sum = sum + pf[2];
            sum = sum + pf[4];
            pf += 8;
            --rounds;
        } while (rounds != 0);
    }
    if (i < (unsigned)count) {
        float* pf = (float*)((char*)h->entries + 4 + i * 8);
        int left = count - (int)i;
        do {
            sum = *pf + sum;
            pf += 2;
            --left;
        } while (left != 0);
    }
    return sum;
}

// From src/ThirdParty_Scaleform/0x00943280_FUN_00943280.cpp
// FUNCTION: 0x00943280
int GFxStaticTextCharacterDef::vfunction5(float* bounds, int, int) {
    if (bounds[0] <= unk18 && bounds[0] >= unk10 && bounds[1] <= unk1C && bounds[1] >= unk14)
        return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x00943420_FUN_00943420.cpp
// FUNCTION: 0x00943420
void FUN_00943420_Context::FUN_00943420(Source* source, int count, int a, int b) {
FUN_00943320(count); int i=0; while (i<count) { Pair* p=&data[i]; p->x=source->FUN_00915F70(a); p=&data[i]; p->y=(float)source->FUN_00916080(b); ++i; }
}

// From src/ThirdParty_Scaleform/0x00943A50_FUN_00943A50.cpp
// FUNCTION: 0x00943A50
void Obj943A50::Copy(const Src943A50& src) {
    b8 = src.b10;
    b9 = src.b11;
    b7 = 0x80;
    bA = src.b12;
    if ((src.b13 & 1) == 0) {
        b13 = src.b13 & 0xfe;
        b14 = src.b14;
        b15 = src.b15;
        b16 = src.b16;
        d18 = src.d20;
        w1c = src.w1c;
        w1e = src.w1e;
    }
}

// From src/ThirdParty_Scaleform/0x00943AB0_FUN_00943AB0.cpp
// FUNCTION: 0x00943AB0
void GFxStaticTextCharacter::vfunction27(bool on, int unused)
{
    if (on) {
        flags13c |= 2;
        return;
    }
    flags13c &= 0xfd;
}

// From src/ThirdParty_Scaleform/0x00943D40_FUN_00943D40.cpp
// FUNCTION: 0x00943D40
Data* Data::Init() {
    unk00 = 0;
    unk04 = 0;
    unk08 = 0;
    unk0C = 0;
    unk10 = 0;
    unk1C = 0.0f;
    unk18 = 0.0f;
    unk24 = 0;
    unk20 = 1.0f;
    return this;
}
