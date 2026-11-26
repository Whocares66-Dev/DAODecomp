#include "CCParty.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "MessageRegistry.h"
#include "SelectPreviousCharacterMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Gff4 {
class BlockRef {
public:
    void GetStructField(void* out, unsigned int id);
};
}

class PlotManager {
public:
    void Load(void* saveStruct);
};

class Inventory {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void Load(void* savedParty);
};

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef bool (CCParty::*PartyHandler)(const SelectPreviousCharacterMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<CCParty, SelectPreviousCharacterMessage, &CCParty::HandleMessage> Handler;
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler()
{
    *reinterpret_cast<PartyHandler*>(&handlerFn) = &CCParty::HandleMessage;
}
} }

// From src/Game/0x0062EF80_CCParty_StaticClassInfo.cpp
// FUNCTION: 0x0062EF80
DAO_IMPLEMENT_CLASS_INFO(CCParty, SmartData::SmartObject::StaticClassInfo())

// From src/Game/0x0062F320_CCParty_LoadFromSave.cpp
// FUNCTION: 0x0062F320
void CCParty::LoadFromSave(void* savedParty)
{
    int local_c[3];
    if (*(int*)savedParty != 0) {
        ((Gff4::BlockRef*)savedParty)->GetStructField(local_c, 0x4010);
        if (local_c[0] != 0) {
            EnsurePlotManager();
            if (this->plotManager != 0) {
                this->plotManager->Load(local_c);
            }
        }
        if (this->inventory != 0) {
            this->inventory->Load(savedParty);
        }
    }
    this->vf64();
}

// From src/Game/0x00639730_CCParty_RegisterHandler_SelectPreviousCharacterMessage.cpp
// FUNCTION: 0x00639730
void CCParty::RegisterHandler_SelectPreviousCharacterMessage()
{
    Handler* h;
    void* mem = ::operator new(0x10);
    if (mem != 0) {
        h = new (mem) Handler();
    } else {
        h = 0;
    }
    if (!(SelectPreviousCharacterMessage::GetType::s_guard & 1)) {
        SelectPreviousCharacterMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()), reinterpret_cast<unsigned int*>(&SelectPreviousCharacterMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
