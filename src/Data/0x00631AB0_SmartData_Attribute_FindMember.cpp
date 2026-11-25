#include "CClientExoApp.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"

// FUNCTION: 0x00631AB0
template<>
void* SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    ECBase::ECDynArray<unsigned int>* array = GetValueAddress();
    if (token < array->InlineSize()) {
        CCObject* obj = g_clientExoApp->GetObjectById((*array)[token]);
        if (obj) {
            return (char*)obj + 0x34;
        }
    }
    return &SmartData::g_nullAttribute;
}
