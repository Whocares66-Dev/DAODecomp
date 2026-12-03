// The original translation unit of the object 0x00401DB0..0x00401ED0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define LOCSTRING_COPY_CTOR
#define LOCSTRING_DTOR
#define LOCSTRING_ASSIGN
#include "IGUISystem.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Messages/Observer.h"        // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)

#include "LocString.h"
#include "CClientOptions.h"
#include "CTlkTable.h"

extern CTlkTable *g_tlkTable;

extern CClientOptions *g_ClientOptions;

static __forceinline bool LookupText(CTlkTable *table, unsigned id, unsigned char flag, ECBase::ECString *text)
{
    table->tlkFlag = flag;
    return table->GetString(id, text, 0);
}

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
LocString &LocString::operator=(const LocString &other)
{
    resolved = other.resolved;
    stringId = other.stringId;
    text = other.text;
    tlkFlag = other.tlkFlag;
    hasText = other.hasText;
    isLiteral = other.isLiteral;
    return *this;
}
