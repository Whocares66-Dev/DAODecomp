#include <string.h>

struct GFxDisplayTransform { int x,y; double xscale,yscale,rotation; float m[6]; };
struct FUN_009966E0_owner { float* FUN_009966E0(); };
struct GFxCharacterX {
 char pad0[0x48]; float matrix[6]; char pad60[0x3c]; FUN_009966E0_owner* unk9C; char padA0[0x24]; unsigned short unkC4;
 GFxDisplayTransform* GetDisplayTransform(GFxDisplayTransform*) const;
 void FUN_0097C210(const GFxDisplayTransform&);
 GFxDisplayTransform* FUN_0092C6C0(GFxDisplayTransform*, bool);
};
// Updates the display transform using the transformed point when dirty.

struct GMatrix2D { float m[6]; void SetIdentity(); };
struct Params { int a, b; short c; char d, e, f, g; };
struct Bounds { int a, b; double c, d, e; GMatrix2D matrix; };
class GFxEditTextCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(Params*);
 char pad[0x80]; int unk84;
 void FUN_0092C6C0(Bounds*, bool);
 void FUN_0092D800();
};
// Initializes character state and default bounds when absent.

struct Pair { float x, y; };
struct Buffer {
    Pair* data;
    int count;
    void FUN_0096F340(int count);
    void FUN_0092D880(const Pair& value);
};

struct Holder { void* value; bool active; void* Set(void* p); };
void FUN_00928AD0(void* p);
// Assigns a pointer, releasing the previous owned value.

struct StrRef { const char* text; };
struct StrHolder { StrRef* ref; bool FUN_0092F920(StrRef* const* other) const; };
// Compares the strings referenced by two objects.

struct StringNode { const char* text; };
struct StringRef { StringNode* node; };
struct FUN_0092F970_Type {
    StringNode* ref;
    bool FUN_0092F970(const StringRef* other) const;
};
// Compares the wrapped byte strings lexicographically.

struct FUNClass {
    int pad[2];
    int value;
    void FUN_009808A0();
};
struct FUNHolder { FUNClass* value; bool FUN_0092F9C0(const FUNHolder& other) const; };
// Compares values at +8, initializing the argument value when zero.

__forceinline int helper2(char b) { if (b == 3 || b == 4) return 1; return 0; }
__forceinline int helper(char a,char b) { if (a == 3 || a == 4) return helper2(b); return 0; }

// Compares two tags, treating 3 and 4 as equivalent.

// Returns whether the byte at this is 8 or 11 (a Scaleform tag byte check).
class GFxTagByte {
public:
    char tag;
    int IsTag8Or11() const;
};

#pragma pack(push, 4)
struct Thing {
    unsigned char state;
    double value;
    double FUN_00983A20(void* p);
    void FUN_00983360();
    void FUN_0092FA60(void* a, Thing* b);
};
#pragma pack(pop)
// Subtracts the converted value of the second operand from this value.

#pragma pack(push, 4)
struct FUN_0092FAB0_Type {
    unsigned char state;
    double value;
    double FUN_00983A20(int* arg);
    void FUN_00983360();
    void FUN_0092FAB0(int* arg, FUN_0092FAB0_Type* other);
};
#pragma pack(pop)

// FUN_0092FAB0 multiplies values from two objects and stores the result.

// From src/ThirdParty_Scaleform/0x0092C6C0_FUN_0092C6C0.cpp
// FUNCTION: 0x0092C6C0
GFxDisplayTransform* GFxCharacterX::FUN_0092C6C0(GFxDisplayTransform* out, bool force) {
 GetDisplayTransform(out);
 if (force || (unkC4 & 0x2000)) {
  float* p = unk9C->FUN_009966E0();
  float xy[2]; xy[0] = p[0]; xy[1] = p[1];
  float m[8];
  for (int i=0;i<6;++i) m[i+2]=matrix[i];
  double x = xy[0];
  double tx = x*((volatile float&)m[2]);
  double y = xy[1];
  tx += y*((volatile float&)m[3]); tx += ((volatile float&)m[4]);
  double ty = xy[0]*((volatile float&)m[5]); ty += xy[1]*((volatile float&)m[6]); ty += ((volatile float&)m[7]);
  out->x = (int)(tx > 0 ? tx + 0.5 : tx - 0.5);
  out->y = (int)(ty > 0 ? ty + 0.5 : ty - 0.5);
  FUN_0097C210(*out);
  unkC4 &= ~0x2000;
 }
 return out;
}

// From src/ThirdParty_Scaleform/0x0092D800_FUN_0092D800.cpp
// FUNCTION: 0x0092D800
void GFxEditTextCharacter::FUN_0092D800() {
 Params p; p.a=1; p.b=0; p.c=0; p.d=0; p.e=-1; p.f=0; p.g=0;
 v27(&p);
 if (!unk84) {
  Bounds b; b.matrix.SetIdentity(); b.e=0.0; b.d=100.0; b.c=100.0; b.b=0; b.a=0;
  FUN_0092C6C0(&b, true);
 }
}

// From src/ThirdParty_Scaleform/0x0092D880_FUN_0092D880.cpp
// FUNCTION: 0x0092D880
void Buffer::FUN_0092D880(const Pair& value) {
    int next = count + 1;
    FUN_0096F340(next);
    Pair* slot = data + next - 1;
    float y = value.y;
    slot->x = value.x;
    slot->y = y;
}

// From src/ThirdParty_Scaleform/0x0092E1E0_FUN_0092E1E0.cpp
// FUNCTION: 0x0092E1E0
void* Holder::Set(void* p) { if(value != p) { if(value && active) { active = 0; FUN_00928AD0(value); } value = p; } int nonnull = p != 0; __assume(nonnull < 2); active = reinterpret_cast<bool&>(nonnull); return this; }

// From src/ThirdParty_Scaleform/0x0092F920_FUN_0092F920.cpp
// FUNCTION: 0x0092F920
bool StrHolder::FUN_0092F920(StrRef* const* other) const
{
    return strcmp(ref->text, (*other)->text) < 0;
}

// From src/ThirdParty_Scaleform/0x0092F970_FUN_0092F970.cpp
// FUNCTION: 0x0092F970
bool FUN_0092F970_Type::FUN_0092F970(const StringRef* other) const {
    return strcmp(ref->text, other->node->text) > 0;
}

// From src/ThirdParty_Scaleform/0x0092F9C0_FUN_0092F9C0.cpp
// FUNCTION: 0x0092F9C0
bool FUNHolder::FUN_0092F9C0(const FUNHolder& other) const {
    if (!other.value->value) other.value->FUN_009808A0();
    return value->value == other.value->value;
}

// From src/ThirdParty_Scaleform/0x0092F9F0_FUN_0092F9F0.cpp
// FUNCTION: 0x0092F9F0
char __fastcall FUN_0092F9F0(const char* self, void*, const char* other) { char a=*self; char b=*other; if (a != b) return helper(a,b); return true; }

// From src/ThirdParty_Scaleform/0x0092FA20_FUN_0092FA20.cpp
// FUNCTION: 0x0092FA20
int GFxTagByte::IsTag8Or11() const {
    if (tag != 8 && tag != 11) {
        return 0;
    }
    return 1;
}

// From src/ThirdParty_Scaleform/0x0092FA40_FUN_0092FA40.cpp
// FUNCTION: 0x0092FA40
int __fastcall FUN_0092FA40(const unsigned char* value) {
    if (*value != 3 && *value != 4) return 0;
    return 1;
}

// From src/ThirdParty_Scaleform/0x0092FA60_FUN_0092FA60.cpp
// FUNCTION: 0x0092FA60
void Thing::FUN_0092FA60(void* a, Thing* b) {
    double result = FUN_00983A20(a) - b->FUN_00983A20(a);
    if (state >= 5) FUN_00983360();
    value = result;
    state = 3;
}

// From src/ThirdParty_Scaleform/0x0092FAB0_FUN_0092FAB0.cpp
// FUNCTION: 0x0092FAB0
void FUN_0092FAB0_Type::FUN_0092FAB0(int* arg, FUN_0092FAB0_Type* other) {
    double first = other->FUN_00983A20(arg);
    double result = FUN_00983A20(arg) * first;
    if (state >= 5) {
        FUN_00983360();
    }
    value = result;
    state = 3;
}
