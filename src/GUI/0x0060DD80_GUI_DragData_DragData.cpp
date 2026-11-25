#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include "Messages/Observer.h"
// These two inherited slots have out-of-line base implementations in this
// hierarchy. Convert only their pure specifiers to static constant initializers;
// the included class still owns the declarations and its layout is unchanged.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"
// Observable.h supplies the concrete observable, with independent support types.
#include "Messages/Observable.h"

// The imported STL's string family is unused by the adopted interfaces.
// Retain the original ABI declaration for the game's out-of-line string calls.

unsigned int __cdecl Crc32Wide(void*, int);

namespace GUI { class DragData : public SmartData::SmartObject {
public:
    DragData();
    virtual ~DragData();
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a058;
SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a080;
SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a090;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a0A0;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a0C8;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a0F0;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a118;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a140;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a168;
SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a190;
SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1B8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1C8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1D8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1E8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a1F8;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a208;
SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> a218;
}; }
// A member registered under its name's hash: the name is the caller's temporary (AGENTS.md).
static __forceinline void RegisterDragMember(SmartData::IAttribute* object, const ECBase::ECString& name, void* value)
{
    unsigned id = Crc32Wide((void*)name.c_str(), name.size());
    object->AddMember(id, value);
    object->SetMemberName(const_cast<ECBase::ECString*>(&name), id);
}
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
    RegisterDragMember(this, L"DragImage", &a058);
    RegisterDragMember(this, L"AbilityID", &a080);
    RegisterDragMember(this, L"ObjectID", &a090);
    RegisterDragMember(this, L"ItemTag", &a0A0);
    RegisterDragMember(this, L"RefTemplate", &a0C8);
    RegisterDragMember(this, L"DragSource", &a0F0);
    RegisterDragMember(this, L"OnPickupCallback", &a118);
    RegisterDragMember(this, L"OnValidDropCallback", &a140);
    RegisterDragMember(this, L"OnInvalidDropCallback", &a168);
    RegisterDragMember(this, L"DragAbortAttribute", &a190);
    RegisterDragMember(this, L"StackSize", &a1B8);
    RegisterDragMember(this, L"InfiniteStock", &a1C8);
    RegisterDragMember(this, L"OwnedByStore", &a1D8);
    RegisterDragMember(this, L"OwnedByBook", &a1E8);
    RegisterDragMember(this, L"OwnedByInventory", &a1F8);
    RegisterDragMember(this, L"OwnedByQuickbar", &a208);
    RegisterDragMember(this, L"Indestructible", &a218);
}
