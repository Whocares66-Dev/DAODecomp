// The original translation unit of the object 0x005C5A60..0x005C5E20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/DataPCH.h"
#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"
#include "SmartData/Attribute.h"

// From src/Data/0x005C5A60_SmartData_SmartObject_GetOwner.cpp
// FUNCTION: 0x005C5A60
void *SmartData::SmartObject::GetOwner()
{
    return this;
}

// FUNCTION: 0x005C5A70
SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                     SmartData::NamedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005C5B00 [thunk]:SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x005C5B10 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'

// From src/Data/0x005C5B30_SmartData_SmartObject_SmartObject.cpp
// FUNCTION: 0x005C5B30
SmartData::SmartObject::~SmartObject()
{
    unsigned int hash = TokenManager::Get()->FindKeyOfObject(this);
    if (hash != 0xffffffff)
    {
        TokenManager::Get()->ClearObject(hash);
    }
}

// FUNCTION: 0x005C5BD0 [thunk]:SmartData::SmartObject::`vector deleting destructor'
// FUNCTION: 0x005C5BE0 [thunk]:SmartData::SmartObject::`vector deleting destructor'
// FUNCTION: 0x005C5BF0 [thunk]:SmartData::SmartObject::`vector deleting destructor'
// FUNCTION: 0x005C5C00 SmartData::SmartObject::`scalar deleting destructor'

// FUNCTION: 0x005C5C20
SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                     SmartData::NamedMemberLookup>::
    Attribute(const ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > &value)
    : InternalStorage<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > >(value)
{
}

// From src/Data/0x005C5CA0_SmartData_SmartObject_SmartObject.cpp
// FUNCTION: 0x005C5CA0
SmartData::SmartObject::SmartObject()
    : Attribute(ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >())
{
}

// From src/Data/0x005C5D60_SmartData_SmartObject_SmartObject.cpp
// Clone passes *this to the copy constructor, which initializes an empty
// Attribute.
// FUNCTION: 0x005C5D60
SmartData::SmartObject::SmartObject(const SmartObject &)
    : Attribute(ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >())
{
}

// Assigning a FilteredGroupedItemView::Entry (0x007F89E0) preserves the destination
// object and its registered members. The call at 0x007F89E9 folds to ret 4 (0x00455850).
void SmartData::SmartObject::operator=(const SmartObject &)
{
}
