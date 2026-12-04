// The original translation unit of the object 0x00A58230..0x00A583F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "CGameObject.h"
#include "ECBase/ECString.h"
#include "Gff4/Template.h"
#include "RimLoadedMessage.h"
#include "Messages/DataStream.h"
#include <new>
#include "RIMTreeManager.h"
#include "Gff4/StructReader.h"
#include "ECResMan/ResMan.h"
#include <stddef.h>

namespace
{
typedef RIMTreeManager StdLayoutClass0;

typedef char StdOffset0_rootTree[offsetof(StdLayoutClass0, rootTree) == 0x8 ? 1 : -1];

typedef char StdOffset0_loadedTrees[offsetof(StdLayoutClass0, loadedTrees) == 0xC ? 1 : -1];

typedef char StdOffset0_loadingTrees[offsetof(StdLayoutClass0, loadingTrees) == 0x1C ? 1 : -1];

typedef char StdOffset0_queuedTrees[offsetof(StdLayoutClass0, queuedTrees) == 0x2C ? 1 : -1];

typedef char StdOffset0_unloadingTrees[offsetof(StdLayoutClass0, unloadingTrees) == 0x3C ? 1 : -1];

typedef char StdOffset0_unloadTimer[offsetof(StdLayoutClass0, unloadTimer) == 0x4C ? 1 : -1];

typedef char StdOffset0_childTrees[offsetof(StdLayoutClass0, childTrees) == 0x50 ? 1 : -1];

} // namespace

#include "RimUnloadedMessage.h"

// From src/Game/0x00A58230_CGameObject_CGameObject.cpp
// FUNCTION: 0x00A58230
CGameObject::~CGameObject()
{
}

// From src/Game/0x00A58240_CGameObject_CGameObject.cpp
// FUNCTION: 0x00A58240
CGameObject::CGameObject(unsigned char objectType, unsigned int objectId) : CGameObject_data(0u)
{
    CGameObject_data.Set(objectId);
    this->objectType = objectType;
}

// From src/Game/0x00A582C0_CGameObject_SaveToStruct.cpp
// FUNCTION: 0x00A582C0
void CGameObject::SaveToStruct(void *saveBlock)
{
    int value = CGameObject_data.Get();
    ((Gff4::BlockRef *)saveBlock)->SetInt32(0x17, &value);
}

// From src/Game/0x00A582E0_CGameObject_DefineObjectIdField.cpp
// FUNCTION: 0x00A582E0
void CGameObject::DefineObjectIdField(void *saveTemplate, void *registry)
{
    (void)registry;
    Gff4::Template *schema = static_cast<Gff4::Template *>(saveTemplate);
    schema->AddField(0x17, Gff4::FieldType(5));
}

// FUNCTION: 0x00A58300
ECBase::ECDynArray<ECBase::ECString> *RIMTree::GetAddress_0x48()
{
    return &rimNames;
}

// Slot 7: not a module (0x004137B0, the shared "return 0").
int CGameObject::AsModule()
{
    return 0;
}

// From src/Messaging/0x00A58330_RimLoadedMessage_RimLoadedMessage_FromName.cpp
// FUNCTION: 0x00A58330
RimLoadedMessage::RimLoadedMessage(const ECBase::ECString &name) : Messages::GameMessage(), rimName(name)
{
}

// From
// src/Messaging/0x00A58390_RimUnloadedMessage_RimUnloadedMessage_FromName.cpp
// FUNCTION: 0x00A58390
RimUnloadedMessage::RimUnloadedMessage(const ECBase::ECString &n) : name(n)
{
}
