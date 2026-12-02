#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo SmartData::SmartObject::s_classInfo = {-1, 0};

// From src/Data/0x00402B30_SmartData_SmartObject_RegisterClass.cpp
// Inlines StaticClassInfo() and the guarded link in
// MessageObserver::RegisterClass (0x00402A90).
// FUNCTION: 0x00402B30
int SmartData::SmartObject::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        MessageObserverClassInfo();
    }
    return (int)&Messages::MessageReceiver::s_classInfo;
}

// From src/Data/0x004A9C40_SmartData_SmartObject_GetClassInfo.cpp
// FUNCTION: 0x004A9C40
Messages::ClassInfo *SmartData::SmartObject::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/Data/0x004A9C80_SmartData_SmartObject_Clone.cpp
// FUNCTION: 0x004A9C80
SmartData::SmartObject *SmartData::SmartObject::Clone()
{
    return new SmartObject(*this);
}

// From src/Data/0x005C5A60_SmartData_SmartObject_GetOwner.cpp
// FUNCTION: 0x005C5A60
void *SmartData::SmartObject::GetOwner()
{
    return this;
}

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
