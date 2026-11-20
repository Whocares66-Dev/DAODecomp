#include <stddef.h>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxClass {
public:
    int unk[6];
    FxClass(const char* name, void* base, FxClass* parent, int size, void* (*ctor)());
    void* operator new(size_t n) { return FxAlloc(n); }
};
FxClass* fun_00A12A70();
}}
extern OC3Ent::Face::FxClass* DAT_00C4BDA0;
void* FUN_00A131B0();

static __forceinline OC3Ent::Face::FxClass* GetBase()
{
    if (!DAT_00C4BDA0)
        DAT_00C4BDA0 = OC3Ent::Face::fun_00A12A70();
    return DAT_00C4BDA0;
}

// Registers the FxFaceGraphNodeLink class descriptor.
// FUNCTION: 0x00A13220
OC3Ent::Face::FxClass* CreateFaceGraphNodeLinkClass()
{
    return new OC3Ent::Face::FxClass("FxFaceGraphNodeLink", 0, GetBase(), 0x24, FUN_00A131B0);
}
