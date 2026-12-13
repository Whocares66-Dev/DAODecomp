#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GUI/Ingredient.h"

namespace GUI
{
// Allocated size 0x18C (0x007279D3).
class Recipe : public SmartData::SmartObject
{
  public:
    virtual ~Recipe();                                           // override slot 4, 0x00727450
    void AddIngredient(const ECBase::ECString *name, int count); // 0x007273C0
    Recipe(int id, unsigned type, unsigned skill, const ECBase::ECString &name,
           const ECBase::ECString &product); // 0x00726BE0

    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        recipeId; // +0x58
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        recipeType; // +0x68
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        recipeSkill; // +0x78
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        recipeName; // +0x88
    SmartData::Attribute<ECBase::ECDynArray<Ingredient *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification>
        ingredients; // +0xB0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        productResRef; // +0xCC
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        productName; // +0xF4
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        productIcon; // +0x11C
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        productDescription; // +0x144
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        productAbilityId; // +0x16C
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        haveAllIngredients; // +0x17C
};
} // namespace GUI
