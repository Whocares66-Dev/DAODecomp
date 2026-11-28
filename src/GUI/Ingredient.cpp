#include "GUI/Ingredient.h"
#include "CResRef.h"
#include "ItemTemplate.h"

// Ingredient declares no destructor: the compiler-generated one (no vftable
// stores, as in the exe) is emitted here.

// FUNCTION: 0x00726200 GUI::Ingredient::~Ingredient
void EmitIngredientDestructor(GUI::Ingredient *object)
{
    object->GUI::Ingredient::~Ingredient();
}

// FUNCTION: 0x00725E70
GUI::Ingredient::Ingredient(const ECBase::ECString &name, int count)
    : name58(name), attr74((const ECBase::ECString &)ECBase::ECString()),
      attr9C((const ECBase::ECString &)ECBase::ECString()), attrC4(count), attrD4(0), nameE4()
{
    AddNamedMember(L"Name", &attr74);
    AddNamedMember(L"Icon", &attr9C);
    AddNamedMember(L"Need", &attrC4);
    AddNamedMember(L"Have", &attrD4);

    int abilityId;
#pragma pack(push, 1)
    struct DisplayData
    {
        unsigned char pad0, pad1, pad2;
        CResRef ref;
        ECBase::ECString text;
    } display;
#pragma pack(pop)
    display.ref.CResRef::CResRef(name);
    ItemTemplate::ReadDisplay(&display.ref, attr74.GetValueAddress(), attr9C.GetValueAddress(), &display.text,
                              &abilityId);
}
