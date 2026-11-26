#include <GUI/DragData.h>

// From src/GUI/0x0060DD80_GUI_DragData_DragData.cpp
// FUNCTION: 0x0060DD80
GUI::DragData::DragData()
 : a058(ECBase::ECString()),
   a080(0U),
   a090(0U),
   a0A0(ECBase::ECString()),
   a0C8(ECBase::ECString()),
   a0F0(ECBase::ECString()),
   a118(ECBase::ECString()),
   a140(ECBase::ECString()),
   a168(ECBase::ECString()),
   a190(ECBase::ECString()),
   a1B8(0),
   a1C8(false),
   a1D8(false),
   a1E8(false),
   a1F8(false),
   a208(false),
   a218(false)
{
    AddNamedMember(L"DragImage", &a058);
    AddNamedMember(L"AbilityID", &a080);
    AddNamedMember(L"ObjectID", &a090);
    AddNamedMember(L"ItemTag", &a0A0);
    AddNamedMember(L"RefTemplate", &a0C8);
    AddNamedMember(L"DragSource", &a0F0);
    AddNamedMember(L"OnPickupCallback", &a118);
    AddNamedMember(L"OnValidDropCallback", &a140);
    AddNamedMember(L"OnInvalidDropCallback", &a168);
    AddNamedMember(L"DragAbortAttribute", &a190);
    AddNamedMember(L"StackSize", &a1B8);
    AddNamedMember(L"InfiniteStock", &a1C8);
    AddNamedMember(L"OwnedByStore", &a1D8);
    AddNamedMember(L"OwnedByBook", &a1E8);
    AddNamedMember(L"OwnedByInventory", &a1F8);
    AddNamedMember(L"OwnedByQuickbar", &a208);
    AddNamedMember(L"Indestructible", &a218);
}

// From src/GUI/0x0060E6C0_GUI_DragData_DragData.cpp
// FUNCTION: 0x0060E6C0 GUI::DragData::~DragData
void EmitDragDataDestructor(GUI::DragData* object)
{
    object->GUI::DragData::~DragData();
}
