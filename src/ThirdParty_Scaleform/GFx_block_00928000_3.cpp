#include <windows.h>
#include <string.h>

namespace GMemory {
    void __stdcall Free(void*);
}

struct RefData {
    unsigned flags;
    int unk4;
    LONG refs;
    char text[1];
};

struct RCPtr {
    RefData* p;
    void Assign(const RCPtr&);
};

int** __fastcall FUN_0090F280(int**);
void __fastcall FUN_0090FC30(RefData**);
int __fastcall FUN_0090EEA0(void*);

struct Ops {
    void* unk0;
    void (__fastcall *release)(void*, int);
};

struct GFxTextFormat {
    int unk0, unk4;
    Ops* ops;
    int padC[2];
    RCPtr name;
    int pad18[4];
    unsigned short unk28, flags;
};

struct RangeEntry {
    int unk0, start, length;
    GFxTextFormat* format;
};

struct TextBuffer {
    const wchar_t* text;
    unsigned length;
};

struct CursorState {
    int pad0[3];
    GFxTextFormat* format;
    int pad10[3];
    TextBuffer* buffer;
    unsigned cursor;

    RangeEntry* FUN_00987770();
    void FUN_00987800();
};

struct Owner {
    int pad0[7];
    int offset;
    void* FUN_00987690(void*);
};

struct GFxTextAllocator {
    int pad0[5];
    Owner** items;
    unsigned count;
    GFxTextFormat* FUN_0098D5D0(int start, int end);
};

struct Data {
    int pad0[4];
    GFxTextAllocator* allocator;
};

struct Array {
    int unk0[3];
    void FUN_00925040(unsigned count);
    void FUN_00928700(int start, int length, int* values);
};

struct Obj {
    int unk0;
    Array array;
    unsigned unk10[8];
};

class GFxEditTextCharacter {
    char pad0[0x9c];
    Data* data;
    char padA0[0x2c];
    Obj* unkCC;
public:
    void FUN_009287F0();
};

// Groups adjacent text ranges with the same format name and records their start and length.

class ScaleformStandIn {
public:
    int pad0[0x4C];
    unsigned char pad130[2];
    unsigned char byte132;
    float Scaled();
};

// Sets or clears bit 0x40 of the flag byte at +0x133.
class GFxUnnamed {
public:
    char pad0[0x133];
    unsigned char flags133;
    void SetFlag40(bool on);
};

struct Object {
    int pad0[83];
    unsigned char state;
    unsigned char pad14d;
    unsigned char flags;
    void ChangeState(unsigned char value);
};

// Returns the i-th 48-byte entry of the table at +0x8F8, or null for i > 3.
class GFxStub {
public:
    int pad[0x8f8 / 4];
    void* GetEntry(unsigned i);
};

struct ScaleformObject {
    int pad0[0x31];
    unsigned short unkC4;
    void FUN_0091FE30(char enabled);
};

struct Candidate {
    char pad[0xc4];
    unsigned short unkC4;
    void UpdateFlag(bool enabled);
};

// Toggle bit 0x20 in the word at +0xC4.

struct FUN_0092AA10_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0092AA10(char value);
};

// Sets or clears flag bit 3 at offset 0xC4.

// From src/ThirdParty_Scaleform/0x009287F0_FUN_009287F0.cpp
// FUNCTION: 0x009287F0
void GFxEditTextCharacter::FUN_009287F0() {
    Obj* obj = unkCC;
    if (obj) {
        memset(obj->unk10, 0, sizeof(obj->unk10));
        static_cast<Obj* volatile&>(unkCC)->array.FUN_00925040(0);
        GFxTextAllocator* list;
        static_cast<GFxTextAllocator* volatile&>(list) = data->allocator;
        RCPtr name;
        FUN_0090F280(reinterpret_cast<int**>(&name.p));
        unsigned count = list->count;
        int start = 0, length = 0;
        int values[3];

        for (unsigned i = 0; i < count; ++i) {
            Owner* owner = i < list->count ? list->items[i] : 0;
            CursorState cursor;
            owner->FUN_00987690(&cursor);
            while (cursor.cursor < cursor.buffer->length) {
                int pos = cursor.FUN_00987770()->start + owner->offset;
                RangeEntry* entry = cursor.FUN_00987770();
                if ((entry->format->flags & 0x100) && FUN_0090EEA0(&entry->format->name)) {
                    if (name.p->flags & 0x7fffffff) {
                        entry = cursor.FUN_00987770();
                        if (strcmp(name.p->text, entry->format->name.p->text)) {
                            values[1] = 0;
                            values[2] = 0;
                            GFxTextAllocator* allocator = data->allocator;
                            GFxTextFormat* fmt = allocator->FUN_0098D5D0(start, start + length);
                            values[0] = reinterpret_cast<int>(fmt);
                            unkCC->array.FUN_00928700(start, length, values);
                            FUN_0090FC30(&name.p);
                            if (fmt)
                                fmt->ops->release(fmt, 0);
                        } else {
                            length += cursor.FUN_00987770()->length;
                        }
                    }
                    if (!(name.p->flags & 0x7fffffff)) {
                        start = pos;
                        length = cursor.FUN_00987770()->length;
                        entry = cursor.FUN_00987770();
                        name.Assign(entry->format->name);
                    }
                }
                cursor.FUN_00987800();
            }
            GFxTextFormat* ref = cursor.format;
            if (ref)
                ref->ops->release(ref, 0);
        }

        if (name.p->flags & 0x7fffffff) {
            GFxTextAllocator* allocator = data->allocator;
            values[1] = 0;
            values[2] = 0;
            GFxTextFormat* fmt = allocator->FUN_0098D5D0(start, start + length);
            values[0] = reinterpret_cast<int>(fmt);
            unkCC->array.FUN_00928700(start, length, values);
            if (fmt)
                fmt->ops->release(fmt, 0);
        }
        RefData* ref = name.p;
        if (InterlockedExchangeAdd(&ref->refs, -1) - 1 == 0)
            GMemory::Free(ref);
    }
}

// From src/ThirdParty_Scaleform/0x0092A7A0_FUN_0092A7A0.cpp
// FUNCTION: 0x0092A7A0
float ScaleformStandIn::Scaled()
{
    float f = (float)byte132;
    return f * 0.0625;
}

// From src/ThirdParty_Scaleform/0x0092A7E0_FUN_0092A7E0.cpp
// FUNCTION: 0x0092A7E0
float __fastcall FUN_0092A760(unsigned char* param_1)
{
    return param_1[0x135] * 0.0625;
}

// From src/ThirdParty_Scaleform/0x0092A840_FUN_0092A840.cpp
// FUNCTION: 0x0092A840
void GFxUnnamed::SetFlag40(bool on)
{
    if (on) {
        flags133 |= 0x40;
        return;
    }
    flags133 &= 0xbf;
}

// From src/ThirdParty_Scaleform/0x0092A910_FUN_0092A910.cpp
// FUNCTION: 0x0092A910
float __fastcall FUN_0092A910(void* param_1)
{
    return (float)*(short*)((char*)param_1 + 0x13A) / 20.0f;
}

// From src/ThirdParty_Scaleform/0x0092A950_FUN_0092A950.cpp
// FUNCTION: 0x0092A950
void Object::ChangeState(unsigned char value)
{
    flags |= 1;
    unsigned char temp = value;
    temp += temp;
    temp += temp;
    temp ^= state;
    temp &= 0x0c;
    state ^= temp;
}

// From src/ThirdParty_Scaleform/0x0092A970_FUN_0092A970.cpp
// FUNCTION: 0x0092A970
int FUN_0092A970(double x)
{
    union { double d; __int64 q; } u;
    u.d = x;
    if ((u.q & 0x7ff0000000000000LL) == 0x7ff0000000000000LL && (u.q & 0xfffffffffffffLL) != 0)
        return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x0092A9B0_FUN_0092A9B0.cpp
// FUNCTION: 0x0092A9B0
void* GFxStub::GetEntry(unsigned i)
{
    if (i >= 4) {
        return 0;
    }
    return (char*)this + i * 0x30 + 0x8f8;
}

// From src/ThirdParty_Scaleform/0x0092A9D0_FUN_0092A9D0.cpp
// FUNCTION: 0x0092A9D0
void ScaleformObject::FUN_0091FE30(char enabled) {
    if (enabled) {
        unkC4 |= 16;
        return;
    }
    unkC4 &= 0xffef;
}

// From src/ThirdParty_Scaleform/0x0092A9F0_FUN_0092A9F0.cpp
// FUNCTION: 0x0092A9F0
void Candidate::UpdateFlag(bool enabled)
{
    if (enabled)
        unkC4 |= 0x20;
    else
        unkC4 &= 0xffdf;
}

// From src/ThirdParty_Scaleform/0x0092AA10_FUN_0092AA10.cpp
// FUNCTION: 0x0092AA10
void FUN_0092AA10_Target::FUN_0092AA10(char value)
{
    if (value)
        flags |= 8;
    else
        flags &= 0xfff7;
}
