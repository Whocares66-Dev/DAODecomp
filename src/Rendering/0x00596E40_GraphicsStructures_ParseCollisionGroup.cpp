#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// The original narrow-string constructor is absent from the verified string header.
// Keep its external ABI and the lifetime of the 0x1C-byte temporary explicit.
class CollisionGroupName {
    int storage[sizeof(std::wstring) / sizeof(int)];
    void FUN_004C4140(const char* text);
    void FUN_004C0DB0();
public:
    __forceinline CollisionGroupName(const char* text) { FUN_004C4140(text); }
    __forceinline ~CollisionGroupName() { FUN_004C0DB0(); }
};
class GraphicsStructures {
public:
    static int __stdcall ParseCollisionGroup(void* groupName);
};

// FUNCTION: 0x00596E40
int __stdcall GraphicsStructures::ParseCollisionGroup(void* groupName)
{
    ECBase::ECString* s = (ECBase::ECString*)groupName;
    bool b;
    {
        CollisionGroupName t("None");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 0;
    }
    {
        CollisionGroupName t("Particles");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 1;
    }
    {
        CollisionGroupName t("Cloth");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 2;
    }
    {
        CollisionGroupName t("Creatures");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    if (b) {
        return 3;
    }
    {
        CollisionGroupName t("Controllers");
        b = s->EqualsNoCase((ECBase::ECString*)&t);
    }
    return b ? 4 : 0;
}






