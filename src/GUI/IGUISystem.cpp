// The original translation unit of the object 0x00401DB0..0x00401ED0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#define LOCSTRING_COPY_CTOR
#define LOCSTRING_DTOR
#define LOCSTRING_ASSIGN
#include "IGUISystem.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"

#include "LocString.h"
#include "SmartData/Attribute.h"

// Specialized in src/Data/AttributeIntText.cpp (0x00413430).
template <>
ECBase::ECString SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                      SmartData::ObserverNotification>::GetText();

#include "CClientOptions.h"
#include "CTlkTable.h"

extern CTlkTable *g_tlkTable;

extern CClientOptions *g_ClientOptions;

// From src/GUI/0x00401DB0_IGUISystem_StaticClassIdPtr.cpp
// FUNCTION: 0x00401DB0
Messages::ClassInfo *IGUISystem::StaticClassIdPtr() throw(){
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

    // From src/GUI/0x00401E10_IGUISystem_GetClassInfo.cpp
    // FUNCTION: 0x00401E10
    Messages::ClassInfo
    * IGUISystem::GetClassInfo()
{
    return (Messages::ClassInfo *)StaticClassIdPtr();
}

// From src/GUI/0x00401E20_IGUISystem_IGUISystem.cpp
// FUNCTION: 0x00401E20 IGUISystem::~IGUISystem
IGUISystem *MakeIGUISystem()
{
    return new IGUISystem();
}

// FUNCTION: 0x00401E40
int IGUISystem::SceneIdByName(const ECBase::ECString &)
{
    return -1;
}

// FUNCTION: 0x00401E90
inline __declspec(noinline) LocString &LocString::operator=(const LocString &other)
{
    resolved = other.resolved;
    stringId = other.stringId;
    text = other.text;
    tlkFlag = other.tlkFlag;
    hasText = other.hasText;
    isLiteral = other.isLiteral;
    return *this;
}

LocString &dao_emit_LocString_assign(LocString *dst, const LocString &src)
{
    return *dst = src;
}
