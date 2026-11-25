#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "DirtyFlaggable.h"

template<> void Core::VectorBase::VectorRemoveValue<void*>(void** value) throw();

inline DirtyFlaggable::~DirtyFlaggable()
{
    s_registry.VectorRemoveValue<void*>(const_cast<void**>(&((void* const&)this)));
}




class Money : public SmartData::SmartObject, public DirtyFlaggable {
public:
    virtual ~Money();
    virtual void Save(void* blockRef);
    virtual void SaveEmpty(void* blockRef);
    virtual void Load(void* blockRef);
    void UpdateDenominations();
private:
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> gold;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> silver;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> copper;
public:
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> total;
};

// FUNCTION: 0x007CA110
Money::~Money()
{
}
