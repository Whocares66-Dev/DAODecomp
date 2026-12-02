#include "GFxASMouseListener.h"
#include "gfx/GFxObject.h"

// From src/ThirdParty_Scaleform/0x009BF4E0_FUN_009BF4E0.cpp
// FUNCTION: 0x009BF4E0
GFxASMouseListener *GFxASMouseListener::DeletingDestructor(unsigned char flags)
{
    this->GFxASMouseListener::~GFxASMouseListener();
    if (flags & 1)
    {
        ECMemory::Free(this);
    }
    return this;
}

// From src/ThirdParty_Scaleform/0x009C02A0_FUN_009C02A0.cpp
// Cleans up the enclosing object and its listener subobject at +0x34.
// The matched constructor at 0x009C0160 identifies the enclosing class as
// GASMouseCtorFunction; this entry receives its GASCFunctionObject base.
// FUNCTION: 0x009C02A0
void __fastcall GFxASMouseListener::FUN_009C02A0(GASCFunctionObject *object)
{
    char *p = (char *)object;
    FUN_00980BF0((State *)(p + 0x50));
    ((GArrayDataBase<int> *)(p + 0x44))->Clear();
    GArrayDataBase<int> *data = (GArrayDataBase<int> *)(p + 0x38);
    data->FUN_00924580(0);
    if (data->value)
        GMemory::Free(data->value);
    GFxASMouseListener *listener = object ? (GFxASMouseListener *)(p + 0x34) : 0;
    listener->GFxASMouseListener::~GFxASMouseListener();
    object->GASCFunctionObject::~GASCFunctionObject();
}
