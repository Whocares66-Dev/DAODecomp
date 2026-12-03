// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
namespace DirtySDK
{
int TagFieldGetString(int, char *, int, const char *);
int TagFieldGetNumber(int, int);
} // namespace DirtySDK
class TagFieldOwner
{
  public:
    int FUN_0041FC40(const char *);
    __forceinline bool ReadString(const char *key, char *out, int size)
    {
        int f = FUN_0041FC40(key);
        if (f)
        {
            DirtySDK::TagFieldGetString(f, out, size, "");
            return true;
        }
        *out = 0;
        return false;
    }
    __forceinline int ReadNumber(const char *key)
    {
        int f = FUN_0041FC40(key);
        if (f)
            return DirtySDK::TagFieldGetNumber(f, 0);
        return 0;
    }
};
struct Date
{
    virtual void f();
    virtual void set(const char *);
};
struct Change
{
    char name[32];
    int type;
    Date date;
};
struct FeslTagCursor
{
    TagFieldOwner *owner;
    int index;
};
struct Buffer32
{
    int data[8];
};
struct Buffer64
{
    int data[16];
};

struct FeslDataCallback
{
    void(__cdecl *callback)(FeslDataCallback *, int, void *, int);
    int unk4;
    void(__cdecl *fallback)(int, void *, int);
};
struct FeslObject
{
    char pad0[8];
    FeslDataCallback callback;
    char pad14[0x28];
    int unk3C[4];
    int unk4C;
    void FUN_00422670(int value);
};
__forceinline void dispatch(FeslDataCallback *cb, int value, void *data, int extra)
{
    if (cb->callback)
        cb->callback(cb, value, data, extra);
    else if (cb->fallback)
        cb->fallback(value, data, extra);
}

// From src/ThirdParty_Fesl/0x004222B0_FUN_004222B0.cpp
// Reads the next change's name, type and date from tag fields.
// FUNCTION: 0x004222B0
bool __fastcall FUN_004222B0(FeslTagCursor *self, void *, Change *out)
{
    Buffer32 d;
    Buffer64 k;
    char *date = (char *)&d;
    char *key = (char *)&k;
    sprintf(key, "changes.%d.name", self->index);
    if (!self->owner->ReadString(key, out->name, 32))
        return false;
    sprintf(key, "changes.%d.typeId", self->index);
    out->type = self->owner->ReadNumber(key);
    date[0] = 0;
    sprintf(key, "changes.%d.date", self->index);
    self->owner->ReadString(key, date, 32);
    out->date.set(date);
    ++self->index;
    return true;
}

// From src/ThirdParty_Fesl/0x00422670_FUN_00422670.cpp
// Invokes the registered callback, or its fallback, with the object's data.
// FUNCTION: 0x00422670
void FeslObject::FUN_00422670(int value)
{
    dispatch(&callback, value, unk3C, unk4C);
}
