#include <intrin.h>

struct HashText { unsigned hash; int unk4, unk8; unsigned char text[1]; };
struct HashEntry { HashText* value; };
struct HashKey { HashEntry* entry; };
struct HashTable;
struct Result { HashTable* owner; unsigned index; __forceinline bool IsEnd() const; __forceinline unsigned char& GetValue() const; };
struct Pair { HashEntry* key; unsigned char* value; };
struct Slot { int unk0, unk4; unsigned char value; char pad[3]; };
struct HashData { unsigned unk0, mask; Slot slots[1]; };
struct HashTable {
 HashData* unk0;
 Result* FUN_00919010(Result*, HashKey*);
 void FUN_0091B4B0(Pair*, unsigned);
 void FUN_0091D220(HashEntry*, unsigned char*);
};
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
__forceinline bool Result::IsEnd() const {
 if (!owner || !owner->unk0 || index > owner->unk0->mask) return true;
 return false;
}
__forceinline unsigned char& Result::GetValue() const {
 return owner->unk0->slots[index].value;
}
struct HashInput { unsigned length; const unsigned char* text; };
__forceinline unsigned Hash(HashInput input) { return FUN_0090F100(input.text, input.length, 0x1505); }
// Updates an existing value or inserts a key and value into the table.

class GLock { public: void Lock(); void Unlock(); };
typedef struct { void FUN_0091D0D0(int*, int*); } Collection1;
typedef struct { void FUN_0091BAD0(void*); } Collection2;

// Updates two collections under the conditional lock.

// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00917640 empty library name cannot be declared truthfully because the packet identifies the previously matched member FUN_00917220::FUN_00917640; checker rejects that exact member despite 0 differing bytes. Score 4, reference at +0x24; conditional layout and ordered initialization produced identical instructions.
struct FUN_00917220 {
    unsigned char* current;
    unsigned remaining;
    void* FUN_00917640(unsigned);
};
struct Record { volatile unsigned a,b,c,d,e,f,g,h,i; };
struct State {
    char pad0[0x28];
    struct ArenaOwner { char pad[0x10]; FUN_00917220 arena; } *owner;
    char pad2c[0x294];
    unsigned c0,c4,c8,cc,d0,d4,d8,dc;
};
// Allocates a record and transfers the pending fields into it.

struct Value { int a, b; };
struct Item { int a,b,c; };
struct Target {
 virtual void v0(); virtual void v1(); virtual void v2(Value*); virtual void v3(Value*);
};
struct Target2 {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(Value*);
};
struct Object {
 int pad0[10]; Target* unk28; int pad2c[174]; int unk2E4; Target2* unk2E8; Item unk2EC[3];
 Value* FUN_0091E860(Value*, Item*);
 void FUN_0091E8E0();
};
// Applies converted values to the target objects.

struct Data { unsigned flags; int pad[2]; int value; };
struct Cache { int* FUN_009803E0(int*, unsigned); };
struct CacheHolder { int pad[0x23c / 4]; Cache cache; };
struct Owner {
    int pad0[0x78 / 4];
    CacheHolder* holder;
    int** FUN_0091FA50(int** out, Data** input);
};
// Forwards a masked value and payload to the cache, then stores the returned pointer.

// Distance from a value to the range [start, start+count) of a two-field object: signed distance below start, 0 inside, distance above the end.

struct UnknownRange {
    int start;   // +0x00
    int count;   // +0x04
    int FUN_0091FB10(int param) const;
};

struct FUN_0091EEA0_type {
    int FUN_0090EEA0();
};

struct FUN_0091FB50_type {
    int pad0[5];
    FUN_0091EEA0_type sub;
    short pad1[10];
    unsigned short flags;
    int Test();
};

// Tests the flag at +0x2A and, when set, calls FUN_0090EEA0 on this+0x14.

// Scaleform helper that marks a slot present and copies its 13-byte payload.
struct Scaleform_0091FB70 {
    void FUN_0091FB70(int index, const void* source);
};

class GFxCharacter {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual unsigned int vf40();
    char pad04[0x20];
    GFxCharacter* unk24;
    unsigned int FUN_0091FBA0();
};

// Returns the result of virtual slot 0x40 on the object at offset 0x24, or zero.

namespace Eclipse {
class PlatformWin32 {
public:
    virtual ~PlatformWin32();
    virtual bool IsWindowActive();
    virtual void CreateMainWindow();
    virtual bool DestroyMainWindow();
    virtual void vf10();
    virtual void CreateSplashScreen();
    virtual bool PumpSplashScreenMessages();
    virtual void DestroySplashScreen();
    virtual int SetForegroundWindow();
    virtual int ShowMainWindow();
    virtual bool PumpMessages(int* exitCode);
    virtual void ClipCursorToWindow();
    virtual void UnclipCursor();
    virtual void HoldCursor();
    virtual void ReleaseCursor();
    virtual void SetCursorByName();
    virtual bool GetCursorEdge(int* out);
    virtual void SetCursorClientPosition(int x, int y);
    virtual void ApplyPendingDisplayMode();
    virtual void* GetClientRect(int* out);
    virtual void SetPendingDisplayMode(int a, int b, bool windowed);
    virtual bool IsSSESupported();
    virtual void InitializePhysics();
    virtual void* GetExecutableVersion(void* out);
};
}

class EclipseGame {
public:
    void SetDisplayMode(int width, int height, bool fullscreen);
    char pad0[0x24];
    Eclipse::PlatformWin32* platform;
};

class GFxASCharacter {
public:
    int pad0[0x8c / 4];
    unsigned short field_0x8c;
    unsigned short vfunction39();
};

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x90 / 4];
    int textureLoadWidth;
    int textureLoadHeight;
    void SetTextureLoadSize(int width, int height);
};
}

// From src/ThirdParty_Scaleform/0x0091D220_FUN_0091D220.cpp
// FUNCTION: 0x0091D220
void HashTable::FUN_0091D220(HashEntry* entry, unsigned char* value) {
 HashKey key = { entry };
 union { Result result; Pair pair; };
 FUN_00919010(&result, &key);
 if (!result.IsEnd()) {
  result.GetValue() = *value;
  return;
 }
 HashText* text = entry->value;
 HashInput input = { text->hash & 0x7fffffff, text->text };
 pair.key = entry;
 pair.value = value;
 unsigned hash = Hash(input);
 FUN_0091B4B0(&pair, hash);
}

// From src/ThirdParty_Scaleform/0x0091D640_FUN_0091D640.cpp
// FUNCTION: 0x0091D640
void __fastcall FUN_0091D640(char* self, void*, int* a, int b, int* c)
{
    char* locked = 0;
    if (*(int*)(self + 0x70) < 2) {
        locked = self;
        ((GLock*)(self + 0xc4))->Lock();
    }
    ((Collection1*)(self + 0xdc))->FUN_0091D0D0(a, c);
    struct { int* b; int* a; } pair = { &b, a };
    ((Collection2*)(self + 0xe0))->FUN_0091BAD0(&pair);
    if (locked) ((GLock*)(locked + 0xc4))->Unlock();
}

// From src/ThirdParty_Scaleform/0x0091E7B0_FUN_0091E7B0.cpp
// FUNCTION: 0x0091E7B0
Record* __fastcall FUN_0091E7B0(State* s) {
    FUN_00917220* a = &s->owner->arena;
    Record* p;
    if (a->remaining >= 0x24) {
        p = (Record*)a->current;
        a->current += 0x24;
        a->remaining -= 0x24;
    } else p = (Record*)a->FUN_00917640(0x24);
    if (p) {
    p->a=0; p->b=0; p->c=0; p->d=0; p->e=0; p->f=0; p->g=0; p->h=0; p->i=0;
    p->d=s->c0; p->f=s->d0; p->c=s->c8; p->g=s->dc; p->e=s->c4; p->h=s->d4;
    s->c0=0; s->c4=0; s->c8=0; s->d0=0; s->d4=0; s->dc=0;
    return p;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0091E8E0_FUN_0091E8E0.cpp
// FUNCTION: 0x0091E8E0
void Object::FUN_0091E8E0() {
 Value value;
 if (unk2E4 == 1) {
  unk2E8->v13(FUN_0091E860(&value, &unk2EC[1]));
 } else {
  Target* target = unk28;
  typedef void (__thiscall *Method)(Target*, Value*);
  Method* slot = *reinterpret_cast<Method**>(target) + 2;
  (*slot)(target, FUN_0091E860(&value, &unk2EC[unk2E4]));
  target = unk28;
  slot = *reinterpret_cast<Method**>(target) + 3;
  (*slot)(target, FUN_0091E860(&value, &unk2EC[2]));
 }
}

// From src/ThirdParty_Scaleform/0x0091FA50_FUN_0091FA50.cpp
// FUNCTION: 0x0091FA50
int** Owner::FUN_0091FA50(int** out, Data** input) {
    CacheHolder* h = holder;
    Data* data = *input;
    unsigned flags = data->flags & 0x7fffffff;
    int* result = h->cache.FUN_009803E0(&data->value, flags);
    ++result[3];
    *out = result;
    return out;
}

// From src/ThirdParty_Scaleform/0x0091FB10_FUN_0091FB10.cpp
// FUNCTION: 0x0091FB10
int UnknownRange::FUN_0091FB10(int param) const {
    if (param >= start && param <= start + count - 1) return 0;
    if (param < start) return start - param;
    return count - param + start;
}

// From src/ThirdParty_Scaleform/0x0091FB50_FUN_0091FB50.cpp
// FUNCTION: 0x0091FB50
int FUN_0091FB50_type::Test() {
    if ((flags & 0x100) != 0) {
        if (sub.FUN_0090EEA0())
            return 1;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0091FB70_FUN_0091FB70.cpp
// FUNCTION: 0x0091FB70
void Scaleform_0091FB70::FUN_0091FB70(int index, const void* source)
{
    unsigned char mask = 1;
    mask = (unsigned char)(mask << index);
    *(unsigned char*)((char*)this + 0x50) |= mask;

    char* destination = (char*)this + index * 16;
    const char* bytes = (const char*)source;
    *(int*)(destination + 0) = *(const int*)(bytes + 0);
    *(int*)(destination + 4) = *(const int*)(bytes + 4);
    *(int*)(destination + 8) = *(const int*)(bytes + 8);
    destination[12] = bytes[12];
}

// From src/ThirdParty_Scaleform/0x0091FBA0_FUN_0091FBA0.cpp
// FUNCTION: 0x0091FBA0
unsigned int GFxCharacter::FUN_0091FBA0()
{
    if (unk24 != 0)
        return unk24->vf40();
    return 0;
}

// From src/ThirdParty_Scaleform/0x0091FBE0_FUN_0091FBE0.cpp
// FUNCTION: 0x0091FBE0
void EclipseGame::SetDisplayMode(int width, int height, bool fullscreen)
{
    platform->SetPendingDisplayMode(width, height, fullscreen);
}

// From src/ThirdParty_Scaleform/0x0091FC80_FUN_0091FC80.cpp
// FUNCTION: 0x0091FC80
unsigned short GFxASCharacter::vfunction39() {
    return field_0x8c >> 15;
}

// From src/ThirdParty_Scaleform/0x0091FD20_FUN_0091FD20.cpp
// FUNCTION: 0x0091FD20
void D3DDriver::D3DGraphicsDriver::SetTextureLoadSize(int width, int height)
{
    textureLoadWidth = width;
    textureLoadHeight = height;
}
